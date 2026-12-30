cmake_minimum_required(VERSION 3.15)
project(BikiniBottomOpenGL)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Modern GLVND interface on Linux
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
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_SOURCE_DIR}/glad/glad.c"
)

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Link OpenGL and GLFW libraries
target_link_libraries(${PROJECT_NAME}
    OpenGL::GL
    glfw
)

# Link dl only on Linux
if(UNIX AND NOT APPLE)
    target_link_libraries(${PROJECT_NAME} dl)
endif()