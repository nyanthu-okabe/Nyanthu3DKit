#pragma once

#include <memory>
#include <flecs.h>
#include "components.h"
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>

// Forward declare GLFWwindow
struct GLFWwindow;

namespace nyanchu {

class Engine {
public:
    Engine();
    ~Engine();

    void init();
    void shutdown();
    bool isRunning();

    void pollEvents();
    void progress(); // Replaces beginFrame/endFrame

    // New API
    flecs::world& getWorld() { return m_world; }
    flecs::entity createEntity(const char* name = nullptr);
    void setTransform(flecs::entity e, glm::vec3 pos, glm::quat rot, glm::vec3 scale);


private:
    GLFWwindow* m_window;
    bool m_isRunning = true;

    flecs::world m_world;
};

} // namespace nyanchu
