#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <string>

namespace nyanchu {

struct Transform {
    glm::vec3 position;
    glm::quat rotation;
    glm::vec3 scale;
};

struct Mesh {
    std::string filePath;
    // In the future, we can add pointers to cached mesh data here
};

} // namespace nyanchu
