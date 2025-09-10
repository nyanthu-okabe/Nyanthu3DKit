#pragma once

#include <bgfx/bgfx.h>
#include <cstdint>
#include "components.h"

// Forward declare GLFWwindow
struct GLFWwindow;

namespace nyanchu {

class RendererBGFX {
public:
    RendererBGFX();
    ~RendererBGFX();

    bool initialize(GLFWwindow* window, uint32_t width, uint32_t height);
    void shutdown();

    void beginFrame();
    void draw(const Transform& transform, const Mesh& mesh);
    void endFrame();

private:
    const bgfx::Memory* loadShader(const char* _name);

    bgfx::VertexLayout m_vertexLayout;
    bgfx::VertexBufferHandle m_vbh;
    bgfx::IndexBufferHandle m_ibh;
    bgfx::ProgramHandle m_program;
    
    uint32_t m_width;
    uint32_t m_height;
};

} // namespace nyanchu
