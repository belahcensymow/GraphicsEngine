#pragma once
#include "Mesh.h"
#include "Object3D.h"
#include "Shared.h"

class DirectionalLight: public Object3D
{
    public:
        Shader* objectsShader = nullptr;
        std::array<float, 3> Ambient;
        std::array<float, 3> Diffuse;
        std::array<float, 3> Specular;
        std::array<float, 3> Direction;
        std::string uniformName;
        DirectionalLight(
            Model& model,
            Shader& lightShader,
            Shader& objectsShader,
            std::string uniformName = "dirLight",
            std::array<float, 3> Ambient = {0.2f, 0.2f, 0.2f},
            std::array<float, 3> Diffuse = {0.2f, 0.2f, 0.2f},
            std::array<float, 3> Specular = {1.0f, 1.0f, 1.0f},
            std::array<float, 3> Direction = {-0.2f, -1.0f, -0.3f});
        void setAmbient   (std::array<float, 3> Ambient);
        void setDiffuse   (std::array<float, 3> Diffuse);
        void setSpecular  (std::array<float, 3> Specular);
        void setDirection (std::array<float, 3> Direction);
};
