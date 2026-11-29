#include "PointLight.h"
#include "Mesh.h"
#include "Object3D.h"
#include <array>
#include <string>

PointLight::PointLight(
    Model& model,
    Shader& lightShader,
    Shader& objectsShader,
    std::string uniformName,
    std::array<float, 3> Position,
    std::array<float, 3> Ambient,
    std::array<float, 3> Diffuse,
    std::array<float, 3> Specular,
    float Constant,
    float Linear,
    float Quadratic)
: Object3D(model, lightShader)
{
    this->objectsShader = &objectsShader;
    SRT({0.2f, 0.2f, 0.2f}, {40.0f, 30.0f, 0.0f}, {1.2f, 1.0f, 2.0f});
    this->uniformName = uniformName;
    this->Position = Position;
    this->Ambient = Ambient;
    this->Diffuse = Diffuse;
    this->Specular = Specular;
    this->Constant = Constant;
    this->Linear = Linear;
    this->Quadratic = Quadratic;

    setPosition(Position);
    setAmbient(this->Ambient);
    setDiffuse(this->Diffuse);
    setSpecular(this->Specular);
    setConstant(Constant);
    setLinear(Linear);
    setQuadratic(Quadratic);
}

void PointLight::setPosition (std::array<float, 3> Position)
{
    objectsShader->setUniform3fv(uniformName + ".Position", Position.data());
}
void PointLight::setAmbient   (std::array<float, 3> Ambient)
{
    objectsShader->setUniform3fv(uniformName + ".Ambient", Ambient.data());
}
void PointLight::setDiffuse   (std::array<float, 3> Diffuse)
{
    objectsShader->setUniform3fv(uniformName + ".Diffuse", Diffuse.data());
}
void PointLight::setSpecular  (std::array<float, 3> Specular)
{
    objectsShader->setUniform3fv(uniformName + ".Specular", Specular.data());
}
void PointLight::setConstant  (float Constant)
{
    objectsShader->setFloat(uniformName + ".Constant", Constant);
}
void PointLight::setLinear    (float Linear)
{
    objectsShader->setFloat(uniformName + ".Linear", Linear);
}
void PointLight::setQuadratic (float Quadratic)
{
    objectsShader->setFloat(uniformName + ".Quadratic", Quadratic);
}
