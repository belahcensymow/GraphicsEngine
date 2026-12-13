#include "minimalPlayground.h"
#include "../Camera.h"
#include "../Shader.h"
#include "../Mesh.h"
#include "../Model.h"
#include "../Object3D.h"
#include <GL/gl.h>

std::vector<Vertex> cubeVertices = {
    {{-0.5f, -0.5f, -0.5f}, { 0.0f,  0.0f, -1.0f}, {0.0f, 0.0f}},
    {{-0.5f,  0.5f, -0.5f}, { 0.0f,  0.0f, -1.0f}, {0.0f, 1.0f}},
    {{ 0.5f,  0.5f, -0.5f}, { 0.0f,  0.0f, -1.0f}, {1.0f, 1.0f}},
    {{ 0.5f,  0.5f, -0.5f}, { 0.0f,  0.0f, -1.0f}, {1.0f, 1.0f}},
    {{ 0.5f, -0.5f, -0.5f}, { 0.0f,  0.0f, -1.0f}, {1.0f, 0.0f}},
    {{-0.5f, -0.5f, -0.5f}, { 0.0f,  0.0f, -1.0f}, {0.0f, 0.0f}},
    {{-0.5f, -0.5f,  0.5f}, { 0.0f,  0.0f,  1.0f}, {0.0f, 0.0f}},
    {{ 0.5f, -0.5f,  0.5f}, { 0.0f,  0.0f,  1.0f}, {1.0f, 0.0f}},
    {{ 0.5f,  0.5f,  0.5f}, { 0.0f,  0.0f,  1.0f}, {1.0f, 1.0f}},
    {{ 0.5f,  0.5f,  0.5f}, { 0.0f,  0.0f,  1.0f}, {1.0f, 1.0f}},
    {{-0.5f,  0.5f,  0.5f}, { 0.0f,  0.0f,  1.0f}, {0.0f, 1.0f}},
    {{-0.5f, -0.5f,  0.5f}, { 0.0f,  0.0f,  1.0f}, {0.0f, 0.0f}},
    {{-0.5f,  0.5f,  0.5f}, {-1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},
    {{-0.5f,  0.5f, -0.5f}, {-1.0f,  0.0f,  0.0f}, {1.0f, 1.0f}},
    {{-0.5f, -0.5f, -0.5f}, {-1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}},
    {{-0.5f, -0.5f, -0.5f}, {-1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}},
    {{-0.5f, -0.5f,  0.5f}, {-1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}},
    {{-0.5f,  0.5f,  0.5f}, {-1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},
    {{ 0.5f,  0.5f,  0.5f}, { 1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},
    {{ 0.5f, -0.5f,  0.5f}, { 1.0f,  0.0f,  0.0f}, {0.0f, 0.0f}},
    {{ 0.5f, -0.5f, -0.5f}, { 1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}},
    {{ 0.5f, -0.5f, -0.5f}, { 1.0f,  0.0f,  0.0f}, {0.0f, 1.0f}},
    {{ 0.5f,  0.5f, -0.5f}, { 1.0f,  0.0f,  0.0f}, {1.0f, 1.0f}},
    {{ 0.5f,  0.5f,  0.5f}, { 1.0f,  0.0f,  0.0f}, {1.0f, 0.0f}},
    {{-0.5f, -0.5f, -0.5f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 1.0f}},
    {{ 0.5f, -0.5f, -0.5f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 1.0f}},
    {{ 0.5f, -0.5f,  0.5f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 0.0f}},
    {{ 0.5f, -0.5f,  0.5f}, { 0.0f, -1.0f,  0.0f}, {1.0f, 0.0f}},
    {{-0.5f, -0.5f,  0.5f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 0.0f}},
    {{-0.5f, -0.5f, -0.5f}, { 0.0f, -1.0f,  0.0f}, {0.0f, 1.0f}},
    {{-0.5f,  0.5f, -0.5f}, { 0.0f,  1.0f,  0.0f}, {0.0f, 1.0f}},
    {{-0.5f,  0.5f,  0.5f}, { 0.0f,  1.0f,  0.0f}, {0.0f, 0.0f}},
    {{ 0.5f,  0.5f,  0.5f}, { 0.0f,  1.0f,  0.0f}, {1.0f, 0.0f}},
    {{ 0.5f,  0.5f,  0.5f}, { 0.0f,  1.0f,  0.0f}, {1.0f, 0.0f}},
    {{ 0.5f,  0.5f, -0.5f}, { 0.0f,  1.0f,  0.0f}, {1.0f, 1.0f}},
    {{-0.5f,  0.5f, -0.5f}, { 0.0f,  1.0f,  0.0f}, {0.0f, 1.0f}}
};
std::vector<unsigned int> cubeIndices = {
    0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16, 17,
    18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35
};
std::vector<Vertex> planeVertices = {
    {{ 5.0f, -0.5f,  5.0f}, {0.0f, -1.0f, 0.0f}, {2.0f, 0.0f}},
    {{-5.0f, -0.5f,  5.0f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},
    {{-5.0f, -0.5f, -5.0f}, {0.0f, -1.0f, 0.0f}, {0.0f, 2.0f}},
    {{ 5.0f, -0.5f,  5.0f}, {0.0f, -1.0f, 0.0f}, {2.0f, 0.0f}},
    {{-5.0f, -0.5f, -5.0f}, {0.0f, -1.0f, 0.0f}, {0.0f, 2.0f}},
    {{ 5.0f, -0.5f, -5.0f}, {0.0f, -1.0f, 0.0f}, {2.0f, 2.0f}}
};
std::vector<unsigned int> planeIndices = {
    0, 1, 2,
    3, 4, 5
};
std::vector<VertexLayout> verticesLayout = {
    {3, GL_FLOAT},
    {3, GL_FLOAT},
    {2, GL_FLOAT},
};
std::array<std::array<float, 3>, 4> pointLightsPositions = {
    {{0.7f, 0.2f, 2.0f}, {2.3f, -3.3f, -4.0f}, {-4.0f, 2.0f, -12.0f}, {0.0f, 0.0f, -3.0f}}
};
void minimalPlayground(GLFWwindow *window) {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glDepthFunc(GL_ONE_MINUS_SRC_ALPHA);
    Shader shader("shaders/texture.glsl");
    Shader lightShader("shaders/light.glsl");
    Camera camera;
    Mesh cubeMesh(cubeVertices, verticesLayout, cubeIndices);
    Model cubeModel(cubeMesh);
    Object3D cube(cubeModel, shader);
    Mesh planeMesh(planeVertices, verticesLayout, planeIndices);
    Model planeModel(planeMesh);
    Object3D plane(planeModel, shader);
    Texture cubeTexture("resources/textures/marble.jpg", "material.Diffuse");
    Texture concreteTexture("resources/textures/concreteTexture.png", "material.Diffuse");
    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        camera.getInput(shader, window);
        cube.setTexture(cubeTexture, 2);
        cube.translate(-1.0f, 0.0f, -1.0f, ABSOLUTE);
        cube.draw();
        cube.translate(2.0f, 0.0f, 0.0f, ABSOLUTE);
        cube.draw();
        plane.setTexture(concreteTexture, 2);
        plane.draw();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}
