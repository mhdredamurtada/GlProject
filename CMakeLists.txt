cmake_minimum_required(VERSION 3.15)
project(BikiniBottomOpenGL)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Force CMake to use the modern GLVND interface on Linux
set(OpenGL_GL_PREFERENCE GLVND)

# Find OpenGL and GLFW on the system
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

# Include directories for project headers and GLAD
include_directories(
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/scene
)

# Recursively gather all .cpp files in src/ (including src/scene/) and glad.c
# CONFIGURE_DEPENDS automatically detects new files when we add them later
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/glad/glad.c"
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Link libraries
target_link_libraries(${PROJECT_NAME} OpenGL::GL glfw dl)