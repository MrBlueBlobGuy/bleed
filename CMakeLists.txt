cmake_minimum_required(VERSION 3.15)

project(BLEED VERSION 0.0.1 LANGUAGES CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Dependencies
add_subdirectory(external/GLFW)
add_subdirectory(external/spdlog)
add_subdirectory(external/GLAD)
add_subdirectory(external/glm)

# Executable
add_executable(BLEED WIN32
 "src/bleed.cpp"
 "bleed.h" "pch.h" "pch.cpp"
 "src/include/core/window.h" "src/window.cpp" 
 "src/include/core/main_window.h"  "src/main_window.cpp" 
 "src/include/core/GLFW_callbacks.h" "src/GLFW_callbacks.cpp" 
 "src/include/bleed.h" "src/include/core/shader.h" "src/shader.cpp" "src/include/core/VBO.h" "src/include/core/VAO.h" "src/VAO.cpp" "src/VBO.cpp" "src/include/core/stb_image.h")

target_precompile_headers(BLEED INTERFACE pch.h)
target_include_directories(BLEED PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/external/GLAD/include")
target_include_directories(BLEED PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/external/glm")

target_include_directories(BLEED PRIVATE "./" "src/include/")

# OpenGL
find_package(OpenGL REQUIRED)

# Link libraries
target_link_libraries(BLEED PRIVATE
    glfw
    spdlog::spdlog
    glad
    OpenGL::GL
)
