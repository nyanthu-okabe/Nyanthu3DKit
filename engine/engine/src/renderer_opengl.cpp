#include "nyanchu/renderer_opengl.h"
#include "platform/platform_utils.h"

#include <iostream>
#include <fstream>
#include <cstdio>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/quaternion.hpp>


namespace nyanchu {

// --- Vertex Data for a Cube ---
struct PosColorVertex {
    float x, y, z;
    uint32_t abgr;
};

static PosColorVertex s_cubeVertices[] = {
    {-1.0f,  1.0f,  1.0f, 0xff000000 },
    { 1.0f,  1.0f,  1.0f, 0xff0000ff },
    {-1.0f, -1.0f,  1.0f, 0xff00ff00 },
    { 1.0f, -1.0f,  1.0f, 0xff00ffff },
    {-1.0f,  1.0f, -1.0f, 0xffff0000 },
    { 1.0f,  1.0f, -1.0f, 0xffff00ff },
    {-1.0f, -1.0f, -1.0f, 0xffffff00 },
    { 1.0f, -1.0f, -1.0f, 0xffffffff },
};

static const uint16_t s_cubeTriList[] = {
    0, 1, 2, 1, 3, 2,
    4, 6, 5, 5, 6, 7,
    0, 2, 4, 4, 2, 6,
    1, 5, 3, 5, 7, 3,
    0, 4, 1, 4, 5, 1,
    2, 3, 6, 3, 7, 6,
};

// --- Renderer Implementation ---

const bgfx::Memory* RendererBGFX::loadShader(const char* _name) {
    char filePath[512];
    // This path needs to be more robust, but this should work for now
    snprintf(filePath, sizeof(filePath), "shaders/opengl/%s", _name);
    
    std::ifstream file(filePath, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cerr << "Failed to open shader file: " << filePath << std::endl;
        return NULL;
    }

    std::streamsize fileSize = file.tellg();
    file.seekg(0, std::ios::beg);
    const bgfx::Memory* mem = bgfx::alloc(static_cast<uint32_t>(fileSize + 1));
    file.read(reinterpret_cast<char*>(mem->data), fileSize);
    mem->data[mem->size-1] = '\0';
    file.close();
    return mem;
}

RendererBGFX::RendererBGFX()
    : m_vbh(BGFX_INVALID_HANDLE)
    , m_ibh(BGFX_INVALID_HANDLE)
    , m_program(BGFX_INVALID_HANDLE)
    , m_width(0)
    , m_height(0)
{}

RendererBGFX::~RendererBGFX() {}

bool RendererBGFX::initialize(GLFWwindow* window, uint32_t width, uint32_t height) {
    m_width = width;
    m_height = height;

    bgfx::PlatformData pd;
    pd.nwh = getNativeWindowHandle(window);

    bgfx::Init bgfxInit;
    bgfxInit.type = bgfx::RendererType::OpenGL;
    bgfxInit.resolution.width = m_width;
    bgfxInit.resolution.height = m_height;
    bgfxInit.resolution.reset = BGFX_RESET_VSYNC;
    bgfxInit.platformData = pd;
    bgfxInit.debug = true;
    bgfxInit.profile = true;

    if (!bgfx::init(bgfxInit)) {
        std::cerr << "Failed to initialize BGFX" << std::endl;
        return false;
    }

    m_vertexLayout
        .begin()
        .add(bgfx::Attrib::Position, 3, bgfx::AttribType::Float)
        .add(bgfx::Attrib::Color0, 4, bgfx::AttribType::Uint8, true)
        .end();

    m_vbh = bgfx::createVertexBuffer(bgfx::makeRef(s_cubeVertices, sizeof(s_cubeVertices)), m_vertexLayout);
    m_ibh = bgfx::createIndexBuffer(bgfx::makeRef(s_cubeTriList, sizeof(s_cubeTriList)));

    bgfx::ShaderHandle vsh = bgfx::createShader(loadShader("vs_cubes.bin"));
    bgfx::ShaderHandle fsh = bgfx::createShader(loadShader("fs_cubes.bin"));
    if (!bgfx::isValid(vsh) || !bgfx::isValid(fsh)) {
        std::cerr << "Failed to load shaders" << std::endl;
        return false;
    }
    m_program = bgfx::createProgram(vsh, fsh, true);

    return true;
}

void RendererBGFX::shutdown() {
    bgfx::destroy(m_ibh);
    bgfx::destroy(m_vbh);
    bgfx::destroy(m_program);
    bgfx::shutdown();
}

void RendererBGFX::beginFrame() {
    const glm::vec3 at = {0.0f, 0.0f,  0.0f};
    const glm::vec3 eye = {0.0f, 0.0f, -5.0f};
    glm::mat4 view = glm::lookAt(eye, at, glm::vec3(0.0f, 1.0f, 0.0f));

    glm::mat4 proj = glm::perspective(glm::radians(60.0f), float(m_width)/float(m_height), 0.1f, 100.0f);

    bgfx::setViewTransform(0, glm::value_ptr(view), glm::value_ptr(proj));
    bgfx::setViewRect(0, 0, 0, m_width, m_height);
    bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0xff0000ff, 1.0f, 0);
    bgfx::touch(0);
}

void RendererBGFX::draw(const Transform& transform, const Mesh& mesh) {
    glm::mat4 model = glm::translate(glm::mat4(1.0f), transform.position);
    model *= glm::toMat4(transform.rotation);
    model = glm::scale(model, transform.scale);

    bgfx::setTransform(glm::value_ptr(model));

    bgfx::setVertexBuffer(0, m_vbh);
    bgfx::setIndexBuffer(m_ibh);

    bgfx::setState(BGFX_STATE_WRITE_RGB | BGFX_STATE_WRITE_A | BGFX_STATE_DEPTH_TEST_LESS);
    bgfx::submit(0, m_program);
}

void RendererBGFX::endFrame() {
    bgfx::frame();
}

} // namespace nyanchu