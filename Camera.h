#pragma once
#include "GL/glew.h"
#include <GLFW/glfw3.h>
#include "Shared.h"

class Shader;

class Camera
{
    public:
        float lastX = 400, lastY = 300;
        float offsetX = 0, offsetY = 0;
        float sensitivity = 0.1f;
        bool mouseFirst = true;
        float lastFrame = -1.0f;

        void updateMouse(GLFWwindow* window);


        float cameraSpeed = 2.5;
        std::array<float, 3> Position;
        std::array<float, 3> Rotation;
        std::array<float, 3> Scale;
        std::array<float, 16> View;
        Camera();
        void getInput(Shader &shader, GLFWwindow *window);
        std::array<float, 3> getPosition();
        std::array<float, 3> getDirection(std::array<float, 3> targetPosition);
        std::array<float, 3> getRight(std::array<float, 3> targetPosition);
        std::array<float, 3> getUp(std::array<float, 3> targetPosition);
        std::array<float, 3> lookAt(std::array<float, 3> targetPosition);
        void applyView(Shader &shader, std::string uniformName = "View");
        std::array<float, 3> getFront();
        std::array<float, 3> getTargetPosition();
        std::array<float, 16> ViewMatrix();

        void goForward(float sensibility = 0.05f);
        void goBackward(float sensibility = 0.05f);
        void goRight(float sensibility = 0.05f);
        void goLeft(float sensibility = 0.05f);
        void lookUp(float sensibility = 1);
        void lookDown(float sensibility = 1);
        void lookRight(float sensibility = 2);
        void lookLeft(float sensibility = 2);

        void rotateRelative(float x, float y);
};
