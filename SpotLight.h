#include "Mesh.h"
#include "Object3D.h"
#include "Shared.h"

/*
    struct SpotLight
    {
        float CutOff;
        float OuterCutOff;

        float Constant;
        float Linear;
        float Quadratic;

        vec3 Ambient;
        vec3 Diffuse;
        vec3 Specular;
    };
 */

class SpotLight: public Object3D
{
    public:
        Shader* objectsShader = nullptr;
        std::array<float, 3> Ambient;
        std::array<float, 3> Diffuse;
        std::array<float, 3> Specular;
        std::string uniformName;
        float CutOff;
        float OuterCutOff;
        float Constant;
        float Linear;
        float Quadratic;
        SpotLight(
            Model& model,
            Shader& lightShader,
            Shader& objectsShader,
            std::string uniformName = "spotLight",
            std::array<float, 3> Position = {0.0f, 0.0f, 0.0f},
            std::array<float, 3> Ambient = {0.05f, 0.05f, 0.05f},
            std::array<float, 3> Diffuse = {0.8f, 0.8f, 0.8f},
            std::array<float, 3> Specular = {1.0f, 1.0f, 1.0f},
            float CutOff = 12.5f,
            float OuterCutOff = 15.0f,
            float Constant = 1.0f,
            float Linear = 0.09f,
            float Quadratic = 0.032f);
        void setPosition    (std::array<float, 3> Position);
        void setAmbient     (std::array<float, 3> Ambient);
        void setDiffuse     (std::array<float, 3> Diffuse);
        void setSpecular    (std::array<float, 3> Specular);
        void setCutOff      (float CutOff);
        void setOuterCutOff (float OuterCutOff);
        void setConstant    (float Constant);
        void setLinear      (float Linear);
        void setQuadratic   (float Quadratic);
};
