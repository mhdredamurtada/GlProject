#include "Camera.h"

Camera::Camera(int width, int height, glm::vec3 position)
{
    Camera::width = width;
    Camera::height = height;
    Position = position;
}

void Camera::updateMatrix(float FOVdeg, float nearPlane, float farPlane)
{
    glm::mat4 view = glm::mat4(1.0f);
    glm::mat4 projection = glm::mat4(1.0f);

    view = glm::lookAt(Position, Position + Orientation, Up);
    projection = glm::perspective(glm::radians(FOVdeg), (float)width / height, nearPlane, farPlane);

    cameraMatrix = projection * view;
}

void Camera::Matrix(Shader& shader, const char* uniform)
{
    glUniformMatrix4fv(glGetUniformLocation(shader.ID, uniform), 1, GL_FALSE, glm::value_ptr(cameraMatrix));
}

void Camera::ProcessScroll(float yOffset)
{
    if (mode == ORBIT)
    {
        orbitRadius -= yOffset * 2.0f;
        orbitRadius = glm::clamp(orbitRadius, 4.0f, 80.0f);
    }
}

void Camera::setDriverSeat(glm::vec3 pos, glm::vec3 forward)
{
    seatPos = pos;
    seatForward = glm::normalize(forward);
}

void Camera::Inputs(GLFWwindow* window, float deltaTime)
{
    // --- Mode switching with keys 1, 2, 3 ---
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
        mode = FREE_ROAM;
    else if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
        mode = ORBIT;
    else if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
    {
        mode = DRIVER_SEAT;
        driverYawOffset = 0.0f;
        driverPitchOffset = 0.0f;
    }

    // --- Cursor lock toggle ---
    // Pressing ESC unlocks the cursor; clicking inside the window re-locks it
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        cursorLocked = false;
        firstClick = true;
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
    if (!cursorLocked && glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
    {
        cursorLocked = true;
        firstClick = true;
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }

    // =========================================================
    // MODE 1: FREE ROAM (Horizontal XZ WASD + Vertical Space/Ctrl)
    // =========================================================
    if (mode == FREE_ROAM)
    {
        float currentSpeed = (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
                                 ? sprintSpeed
                                 : speed;
        float moveStep = currentSpeed * deltaTime;
        float vertStep = verticalSpeed * deltaTime;

        // Flatten Orientation onto the XZ plane so looking down never pushes into the sand
        glm::vec3 flatForward(Orientation.x, 0.0f, Orientation.z);
        if (glm::length(flatForward) > 0.0001f)
            flatForward = glm::normalize(flatForward);
        else
            flatForward = glm::vec3(0.0f, 0.0f, -1.0f);

        glm::vec3 flatRight = glm::normalize(glm::cross(flatForward, Up));

        glm::vec3 nextPos = Position;

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            nextPos += moveStep * flatForward;
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            nextPos -= moveStep * flatForward;
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            nextPos -= moveStep * flatRight;
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            nextPos += moveStep * flatRight;

        // Vertical swimming/flying (independent of look angle)
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
            nextPos += vertStep * Up;
        if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)
            nextPos -= vertStep * Up;

        if (!collisionCheck || !collisionCheck(nextPos))
            Position = nextPos;

        if (cursorLocked)
        {
            if (firstClick)
            {
                glfwSetCursorPos(window, width / 2.0, height / 2.0);
                firstClick = false;
            }

            double mouseX, mouseY;
            glfwGetCursorPos(window, &mouseX, &mouseY);

            float rotX = sensitivity * (float)(mouseY - (height / 2.0)) / height;
            float rotY = sensitivity * (float)(mouseX - (width / 2.0)) / width;

            glm::vec3 newOrientation = glm::rotate(Orientation, glm::radians(-rotX), glm::normalize(glm::cross(Orientation, Up)));
            if (abs(glm::angle(newOrientation, Up) - glm::radians(90.0f)) <= glm::radians(85.0f))
                Orientation = newOrientation;

            Orientation = glm::rotate(Orientation, glm::radians(-rotY), Up);
            glfwSetCursorPos(window, width / 2.0, height / 2.0);
        }
    }

    // =========================================================
    // MODE 2: ORBIT (Rotates around orbitTarget)
    // =========================================================
    else if (mode == ORBIT)
    {
        if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
            orbitRadius = glm::clamp(orbitRadius - 15.0f * deltaTime, 4.0f, 80.0f);
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
            orbitRadius = glm::clamp(orbitRadius + 15.0f * deltaTime, 4.0f, 80.0f);

        if (cursorLocked)
        {
            if (firstClick)
            {
                glfwSetCursorPos(window, width / 2.0, height / 2.0);
                firstClick = false;
            }

            double mouseX, mouseY;
            glfwGetCursorPos(window, &mouseX, &mouseY);

            orbitYaw   += sensitivity * (float)(mouseX - (width / 2.0)) / width;
            orbitPitch += sensitivity * (float)(mouseY - (height / 2.0)) / height;
            orbitPitch  = glm::clamp(orbitPitch, -10.0f, 85.0f);

            glfwSetCursorPos(window, width / 2.0, height / 2.0);
        }

        float yawRad   = glm::radians(orbitYaw);
        float pitchRad = glm::radians(orbitPitch);

        glm::vec3 offset;
        offset.x = orbitRadius * cos(pitchRad) * sin(yawRad);
        offset.y = orbitRadius * sin(pitchRad);
        offset.z = orbitRadius * cos(pitchRad) * cos(yawRad);

        Position = orbitTarget + offset;
        Orientation = glm::normalize(orbitTarget - Position);
    }

    // =========================================================
    // MODE 3: DRIVER'S SEAT (Attached to moving vehicle)
    // =========================================================
    else if (mode == DRIVER_SEAT)
    {
        if (cursorLocked)
        {
            if (firstClick)
            {
                glfwSetCursorPos(window, width / 2.0, height / 2.0);
                firstClick = false;
            }

            double mouseX, mouseY;
            glfwGetCursorPos(window, &mouseX, &mouseY);

            driverYawOffset   -= sensitivity * (float)(mouseX - (width / 2.0)) / width;
            driverPitchOffset -= sensitivity * (float)(mouseY - (height / 2.0)) / height;
            driverYawOffset    = glm::clamp(driverYawOffset, -60.0f, 60.0f);
            driverPitchOffset  = glm::clamp(driverPitchOffset, -35.0f, 35.0f);

            glfwSetCursorPos(window, width / 2.0, height / 2.0);
        }

        Position = seatPos;
        glm::vec3 lookDir = glm::rotate(seatForward, glm::radians(driverYawOffset), Up);
        glm::vec3 right = glm::normalize(glm::cross(lookDir, Up));
        lookDir = glm::rotate(lookDir, glm::radians(driverPitchOffset), right);

        Orientation = glm::normalize(lookDir);
    }
}