#include "application.h"
#include <iostream>
#include <glm/gtx/quaternion.hpp>

Application::Application() {
    m_engine = std::make_unique<nyanchu::Engine>();
}

Application::~Application() {}

bool Application::initialize() {
    m_engine->init();

    // Create a test entity that will be rendered as a cube
    auto cube = m_engine->getWorld().entity("TestCube");
    cube.set<nyanchu::Transform>({
        {0.0f, 0.0f, 0.0f},      // Position
        {1.0f, 0.0f, 0.0f, 0.0f}, // Rotation (quaternion)
        {1.0f, 1.0f, 1.0f}       // Scale
    });
    // The Mesh component is used by the render system, but currently
    // our renderer just draws a cube, so the path is not used yet.
    cube.set<nyanchu::Mesh>({ "models/cube.obj" }); 

    return true;
}

void Application::run() {
    float angle = 0.0f;
    while (m_engine->isRunning()) {
        m_engine->pollEvents();

        // Update entity transform to make it rotate
        auto cube = m_engine->getWorld().lookup("TestCube");
        if (cube.is_alive()) {
            angle += 0.01f;
            if (angle > 360.0f) angle -= 360.0f;
            
            // Rotate around Y and X axis
            glm::quat rotY = glm::angleAxis(angle, glm::vec3(0.0f, 1.0f, 0.0f));
            glm::quat rotX = glm::angleAxis(angle * 0.5f, glm::vec3(1.0f, 0.0f, 0.0f));
            
            cube.get_mut<nyanchu::Transform>()->rotation = rotY * rotX;
        }

        m_engine->progress();
    }
}

void Application::shutdown() {
    m_engine->shutdown();
}