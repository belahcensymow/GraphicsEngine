#include "mainPlayground.h"
#include "../Camera.h"
#include "../Shared.h"
#include "../Object3D.h"
#include "../DirectionalLight.h"
#include "../PointLight.h"
#include "../SpotLight.h"

void mainPlayground(GLFWwindow *window)
{
    std::vector<Vertex> vertices = {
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
    std::vector<unsigned int> indices = {
        0,  1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16, 17,
        18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35
    };
    std::vector<VertexLayout> verticesLayout = {
        {3, GL_FLOAT},
        {3, GL_FLOAT},
        {2, GL_FLOAT},
    };
    float cubePositions[][3] = {
        { 0.0f,  0.0f,  0.0f }, { 2.0f,  5.0f, -15.0f},
        {-1.5f, -2.2f, -2.5f},  {-3.8f, -2.0f, -12.3f},
        {2.4f, -0.4f, -3.5f },  {-1.7f,  3.0f, -7.5f },
        { 1.3f, -2.0f, -2.5f }, { 1.5f,  2.0f, -2.5f },
        { 1.5f,  0.2f, -1.5f},  {-1.3f,  1.0f, -1.5f }
    };
    std::array<std::array<float, 3>, 4> pointLightsPositions = {
        {{0.7f, 0.2f, 2.0f}, {2.3f, -3.3f, -4.0f}, {-4.0f, 2.0f, -12.0f}, {0.0f, 0.0f, -3.0f}}
    };
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    Shader shader("shaders/texture.glsl");
    Shader lightShader("shaders/light.glsl");
    Mesh cubeMesh(vertices, verticesLayout, indices);
    Model cubeModel(cubeMesh);
    Model backpackModel("resources/objects/backpack/backpack.obj");
    Object3D backpack(backpackModel, shader);
    Object3D cube(cubeModel, shader);
    Camera camera;
    shader.setFloat("material.Shininess", 64.0f);
    Texture boxTexture("resources/textures/container2.png", "material.Diffuse");
    Texture boxTextureSpecular("resources/textures/container2_specular.png", "material.Specular");
    DirectionalLight directionalLight(cubeModel, lightShader , shader);
    SpotLight spotLight(cubeModel, lightShader, shader);
    std::vector<PointLight> pointLights;
    for (unsigned int i = 0; i < pointLightsPositions.size(); i++)
        pointLights.emplace_back(cubeModel, lightShader, shader, "pointLights["+ std::to_string(i) + "]", pointLightsPositions[i]);
    while (!glfwWindowShouldClose(window)) {
      glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
      camera.getInput(shader, window);
      camera.applyView(lightShader);
      for (auto& position : cubePositions)
      {
        cube.translate(position[0], position[1], position[2], ABSOLUTE);
        cube.rotate(20 * position[0], 20 * position[1], 20 * position[2], ABSOLUTE);
        cube.setTexture(boxTexture, 2);
        cube.setTexture(boxTextureSpecular, 3);
        cube.rotate(glfwGetTime()*20, glfwGetTime()*30, 0);
        cube.draw();
      }
      backpack.draw();
      directionalLight.draw();
      for (PointLight& pointLight : pointLights) pointLight.draw();
      spotLight.draw();
      glfwSwapBuffers(window);
      glfwPollEvents();
    }
}
