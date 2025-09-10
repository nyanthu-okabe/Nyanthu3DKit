cmake_minimum_required(VERSION 3.16)

project(game_project)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OBJCXX_STANDARD 17)
set(CMAKE_OBJCXX_STANDARD_REQUIRED ON)

add_executable(game
    src/main.cpp
    src/application.cpp
    src/application.h
)

target_include_directories(game PRIVATE
    ../engine/engine/include
    src
)

target_link_libraries(game
    PRIVATE
        nyanthu_engine
)

add_dependencies(game compile_shaders)

if(APPLE)
    target_compile_definitions(game PRIVATE
      GLFW_INCLUDE_NONE
      GLFW_EXPOSE_NATIVE_COCOA
    )
endif()

# This command copies the compiled shaders to the game's output directory
add_custom_command(
    TARGET game
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_BINARY_DIR}/shaders/opengl
    $<TARGET_FILE_DIR:game>/shaders/opengl
)
