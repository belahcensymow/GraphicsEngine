#include "DirectionalLight.h"
#include "Mesh.h"
#include "Object3D.h"
#include <array>

DirectionalLight::DirectionalLight(
    Model& model,
    Shader& lightShader,
    Shader& objectsShader,
    std::string uniformName,
    std::array<float, 3> Ambient,
    std::array<float, 3> Diffuse,
    std::array<float, 3> Specular,
    std::array<float, 3> Direction)
: Object3D(model, lightShader)
{
    this->objectsShader = &objectsShader;
    this->Ambient = Ambient;
    this->Diffuse = Diffuse;
    this->Specular = Specular;
    this->Direction = Direction;
    this->uniformName = uniformName,
    setAmbient(Ambient);
    setDiffuse(Diffuse);
    setSpecular(Specular);
    setDirection(Direction);
}

void DirectionalLight::setAmbient   (std::array<float, 3> Ambient)
{
    objectsShader->setUniform3fv(uniformName + ".Ambient", Ambient.data());
}
void DirectionalLight::setDiffuse   (std::array<float, 3> Diffuse)
{
    objectsShader->setUniform3fv(uniformName + ".Diffuse", Diffuse.data());
}
void DirectionalLight::setSpecular  (std::array<float, 3> Specular)
{
    objectsShader->setUniform3fv(uniformName + ".Specular", Specular.data());
}
void DirectionalLight::setDirection (std::array<float, 3> Direction)
{
    objectsShader->setUniform3fv(uniformName + ".Direction", Direction.data());
}
