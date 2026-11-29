#include "SpotLight.h"
#include "Mathematics.h"
#include "Mesh.h"
#include "Object3D.h"
#include <array>
#include <cmath>
#include <string>

SpotLight::SpotLight(
    Model& model,
    Shader& lightShader,
    Shader& objectsShader,
    std::string uniformName,
    std::array<float, 3> Position,
    std::array<float, 3> Ambient,
    std::array<float, 3> Diffuse,
    std::array<float, 3> Specular,
    float CutOff,
    float OuterCutOff,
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
    this->CutOff = CutOff;
    this->OuterCutOff = OuterCutOff;
    this->Constant = Constant;
    this->Linear = Linear;
    this->Quadratic = Quadratic;
    setPosition(Position);
    setAmbient(this->Ambient);
    setDiffuse(this->Diffuse);
    setSpecular(this->Specular);
    setCutOff(CutOff);
    setOuterCutOff(OuterCutOff);
    setConstant(Constant);
    setLinear(Linear);
    setQuadratic(Quadratic);
}

void SpotLight::setPosition     (std::array<float, 3> Position)
{
    objectsShader->setUniform3fv(uniformName + ".Position", Position.data());
}
void SpotLight::setAmbient      (std::array<float, 3> Ambient)
{
    objectsShader->setUniform3fv(uniformName + ".Ambient", Ambient.data());
}
void SpotLight::setDiffuse     (std::array<float, 3> Diffuse)
{
    objectsShader->setUniform3fv(uniformName + ".Diffuse", Diffuse.data());
}
void SpotLight::setSpecular    (std::array<float, 3> Specular)
{
    objectsShader->setUniform3fv(uniformName + ".Specular", Specular.data());
}
void SpotLight::setCutOff      (float CutOff)
{
    objectsShader->setFloat(uniformName + ".CutOff", std::cosf(radians(CutOff)));
}
void SpotLight::setOuterCutOff (float OuterCutOff)
{
    objectsShader->setFloat(uniformName + ".OuterCutOff", std::cosf(radians(OuterCutOff)));
}
void SpotLight::setConstant    (float Constant)
{
    objectsShader->setFloat(uniformName + ".Constant", Constant);
}
void SpotLight::setLinear      (float Linear)
{
    objectsShader->setFloat(uniformName + ".Linear", Linear);
}
void SpotLight::setQuadratic   (float Quadratic)
{
    objectsShader->setFloat(uniformName + ".Quadratic", Quadratic);
}
