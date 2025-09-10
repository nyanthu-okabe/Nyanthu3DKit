#include "nyanchu/engine.h"
#include "nyanchu/renderer_opengl.h"
#include <GLFW/glfw3.h>
#include <iostream>
#include <memory>

namespace nyanchu {

Engine::Engine() : m_window(nullptr) {
    // Constructor
}

Engine::~Engine() {
    // Destructor
}

void Engine::init() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return;
    }

    m_window = glfwCreateWindow(800, 600, "Nyanthu Engine", NULL, NULL);
    if (!m_window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return;
    }
    glfwMakeContextCurrent(m_window);

    // --- Flecs world initialization ---
    
    // Register components
    m_world.component<Transform>();
    m_world.component<Mesh>();

    // Create a renderer instance and set it as a context
    auto renderer = std::make_shared<RendererBGFX>();
    if (!renderer->initialize(m_window, 800, 600)) {
        std::cerr << "Failed to initialize Renderer" << std::endl;
        return;
    }
    m_world.set<std::shared_ptr<RendererBGFX>>(renderer); // Register as a singleton

    // Register the rendering system
    m_world.system<const Transform, const Mesh>("RenderSystem")
        .each([renderer](const Transform& t, const Mesh& m) {
            // The actual drawing will be done by the renderer
            renderer->draw(t, m);
        });

    m_isRunning = true;
    std::cout << "Engine initialized with Flecs" << std::endl;
}

void Engine::shutdown() {
    auto renderer = m_world.get<std::shared_ptr<RendererBGFX>>();
    if (renderer) {
        (*renderer)->shutdown();
    }

    glfwDestroyWindow(m_window);
    glfwTerminate();
    std::cout << "Engine shutdown" << std::endl;
}

bool Engine::isRunning() {
    return m_isRunning && !glfwWindowShouldClose(m_window);
}

void Engine::pollEvents() {
    glfwPollEvents();
}

void Engine::progress() {
    auto renderer = m_world.get<std::shared_ptr<RendererBGFX>>();
    if(renderer) {
        (*renderer)->beginFrame();
    }

    // This runs all the systems
    m_world.progress();

    if(renderer) {
        (*renderer)->endFrame();
    }
    glfwSwapBuffers(m_window);
}


flecs::entity Engine::createEntity(const char* name) {
    return m_world.entity(name);
}

void Engine::setTransform(flecs::entity e, glm::vec3 pos, glm::quat rot, glm::vec3 scale) {
    e.set<Transform>({pos, rot, scale});
}

} // namespace nyanchu