#include "Camera.h"
#include "Shader.h"
#include <GLFW/glfw3.h>

Camera::Camera()
{
    Position = {0,0,0};
    Rotation = {0,0,0};
    Scale    = {1,1,1};
}

void Camera::updateMouse(GLFWwindow* window)
{
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);
    if (mouseFirst)
    {
        lastX = xpos;
        lastY = ypos;
        mouseFirst = false;
    }
    Rotation[1] += (xpos - lastX) * sensitivity;
    Rotation[0] += (lastY - ypos) * sensitivity;
    lastX = xpos;
    lastY = ypos;
}



void Camera::getInput(Shader &shader, GLFWwindow *window)
{
    float currentFrame = glfwGetTime();
    if (lastFrame < 0) lastFrame = currentFrame;
    float deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;
    updateMouse(window);
    cameraSpeed = 50 * deltaTime;
    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) goForward();
    if(glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) goBackward();
    if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) goLeft();
    if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) goRight();

	if(glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) goForward(1);
    if(glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) goBackward(1);
    if(glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) goLeft(1);
    if(glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) goRight(1);

    if(glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)    lookUp();
    if(glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)  lookDown();
    if(glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) lookRight();
    if(glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  lookLeft();
    if(Rotation[0] >= 90) Rotation[0] = 89;
    else if (Rotation[0] <= -90) Rotation[0] = -89;
    applyView(shader, "View");
}

std::array<float, 3>Camera::getPosition() { return Position; }
std::array<float, 3> Camera::getDirection(std::array<float, 3> targetPosition) { return Normalize(Position - targetPosition); }
std::array<float, 3> Camera::getRight(std::array<float, 3> targetPosition) { return Normalize(crossProduct3({0, 1, 0}, getDirection(targetPosition))); }
std::array<float, 3> Camera::getUp(std::array<float, 3> targetPosition) { return crossProduct3(getDirection(targetPosition), getRight(targetPosition)); }
std::array<float, 3> Camera::lookAt(std::array<float, 3> targetPosition)
{
    std::array<float, 3> F = getDirection(targetPosition);
    return  { std::asin(F[1]), std::atan2(F[2],F[0]), 0.0f };
}
std::array<float, 3> Camera::getFront()
{
    float radPitch = Rotation[0] * 3.14159265f / 180.0f;
    float radYaw   = Rotation[1] * 3.14159265f / 180.0f;
    std::array<float, 3> front;
    front = {
        cosf(radYaw) * cosf(radPitch),
        sinf(radPitch),
        sinf(radYaw) * cosf(radPitch)
    };
    return front;
}

void Camera::applyView(Shader &shader, std::string uniformName)
{
    shader.bind();
    View = ViewMatrix();
    int location = glGetUniformLocation(shader.program, uniformName.c_str());
    glUniformMatrix4fv(location, 1, GL_FALSE, View.data());
    shader.unbind();
}

std::array<float, 3> Camera::getTargetPosition()
{
    float radPitch = Rotation[0] * 3.14159265f / 180.0f;
    float radYaw   = Rotation[1] * 3.14159265f / 180.0f;
    return Position + Normalize({ std::cos(radYaw) * std::cos(radPitch), std::sin(radPitch), std::sin(radYaw) * std::cos(radPitch) });
}
std::array<float, 16> Camera::ViewMatrix()
{
    std::array<float, 3> targetPosition = getTargetPosition();
    std::array<float, 3> D = getDirection(targetPosition);
    std::array<float, 3> R = getRight(targetPosition);
    std::array<float, 3> U = getUp(targetPosition);
    float sx = (Scale[0] != 0.0f) ? (1.0f / Scale[0]) : 1.0f;
    float sy = (Scale[1] != 0.0f) ? (1.0f / Scale[1]) : 1.0f;
    float sz = (Scale[2] != 0.0f) ? (1.0f / Scale[2]) : 1.0f;
    R *= sx; U *= sy; D *= sz;
    float transX = -dotProduct3(R, Position);
    float transY = -dotProduct3(U, Position);
    float transZ = -dotProduct3(D, Position);
    return {
        R[0],   U[0],   D[0],   0.0f,
        R[1],   U[1],   D[1],   0.0f,
        R[2],   U[2],   D[2],   0.0f,
        transX, transY, transZ, 1.0f
    };
}

void Camera::goForward(float sensibility)
{
    std::array<float, 3> M = getDirection(getTargetPosition()) * cameraSpeed * sensibility;
    Position -= M;
}
void Camera::goBackward(float sensibility)
{
    std::array<float, 3> M = getDirection(getTargetPosition()) * cameraSpeed * sensibility;
    Position += M;
}
void Camera::goRight(float sensibility)
{
    std::array<float, 3> M = getRight(getTargetPosition()) * cameraSpeed * sensibility;
    Position += M;
}
void Camera::goLeft(float sensibility)
{
    std::array<float, 3> M = getRight(getTargetPosition()) * cameraSpeed * sensibility;
    Position -= M;
}
void Camera::lookUp(float sensibility) { Rotation[0] += cameraSpeed * sensibility; }
void Camera::lookDown(float sensibility) { Rotation[0] -= cameraSpeed * sensibility; }
void Camera::lookRight(float sensibility) { Rotation[1] += cameraSpeed * sensibility; }
void Camera::lookLeft(float sensibility) { Rotation[1] -= cameraSpeed * sensibility; }

void Camera::rotateRelative(float x, float y)
{
    Rotation[1] += x;
    Rotation[0] += y;
}
