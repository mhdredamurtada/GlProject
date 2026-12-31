#ifndef CAMERA_CLASS_H
#define CAMERA_CLASS_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>
#include <functional>

#include "shaderClass.h"

enum CameraMode
{
    FREE_ROAM = 1,
    ORBIT = 2,
    DRIVER_SEAT = 3
};

class Camera
{
public:
    glm::vec3 Position;
    glm::vec3 Orientation = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::mat4 cameraMatrix = glm::mat4(1.0f);

    bool firstClick = true;
    bool cursorLocked = true; // True = FPS locked/hidden cursor, False = normal cursor

    double lastMouseX = 0.0;
    double lastMouseY = 0.0;
    bool hasLastMouse = false;
    bool escWasPressed = false;

    int width;
    int height;

    // Speeds are in units per second (multiplied by deltaTime)
    float speed = 10.0f;
    float verticalSpeed = 10.0f;
    float sprintSpeed = 20.0f;
    float sensitivity = 0.15f;

    // Current mode (switch with keys 1, 2, 3)
    CameraMode mode = FREE_ROAM;

    // Orbit mode settings
    glm::vec3 orbitTarget = glm::vec3(0.0f, 0.0f, 0.0f);
    float orbitRadius = 20.0f;
    float orbitYaw = 0.0f;     // Horizontal angle in degrees
    float orbitPitch = 20.0f;  // Vertical angle in degrees

    // Driver's Seat mode settings
    glm::vec3 seatPos = glm::vec3(0.0f, 2.0f, 0.0f);
    glm::vec3 seatForward = glm::vec3(0.0f, 0.0f, -1.0f);
    float driverYawOffset = 0.0f;   // Look left/right relative to vehicle
    float driverPitchOffset = 0.0f; // Look up/down relative to vehicle

    // Optional collision check hook for Free Roam:
    // Returns true if the candidate position is blocked (inside a wall/AABB)
    std::function<bool(const glm::vec3&)> collisionCheck = nullptr;

    Camera(int width, int height, glm::vec3 position);

    void updateMatrix(float FOVdeg, float nearPlane, float farPlane);
    void Matrix(Shader& shader, const char* uniform);
    void Inputs(GLFWwindow* window, float deltaTime);

    // Call this from the GLFW scroll callback
    void ProcessScroll(float yOffset);

    // Call this every frame in main.cpp when a vehicle (submarine/rocket) moves
    void setDriverSeat(glm::vec3 pos, glm::vec3 forward);
};

#endif