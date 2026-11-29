#include "minimalPlayground.h"
#include "../Camera.h"
#include "../Shader.h"

void minimalPlayground(GLFWwindow *window) {
  Shader shader("texture.glsl");
  Camera camera;
  float lastFrame = glfwGetTime();
  while (!glfwWindowShouldClose(window)) {
    float currentFrame = glfwGetTime();
    float deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    camera.getInput(shader, window);
    glfwSwapBuffers(window);
    glfwPollEvents();
  }
}
