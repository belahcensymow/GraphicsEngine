#ifndef SHARED_H
#define SHARED_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <iostream>
#include <vector>
#include <string>
#include <array>
#include "Mathematics.h"

struct Vertex
{
    std::array<float, 3> Position = {0.0f, 0.0f, 0.0f};
    std::array<float, 3> Normal = {0.0f, 0.0f, 0.0f};
    std::array<float, 2> TexCoords = {0.0f, 0.0f};
};

struct VertexLayout
{
    unsigned int count;
    int type;
};

enum ShaderType
{
    VERTEX_SHADER = 0,
    FRAGMENT_SHADER = 1,
    UNDEFINED_SHADER = 2,
};

enum TRANSFORMATION_TYPE
{
    RELATIVE,
    ABSOLUTE
};

enum LightType
{
    DIRECTIONAL_LIGHT,
    POINT_LIGHT,
    SPOT_LIGHT,
};

struct DirLightParams
{
    std::array<float, 3> Ambient = {0.2f, 0.2f, 0.2f};
    std::array<float, 3> Diffuse = {0.2f, 0.2f, 0.2f};
    std::array<float, 3> Specular = {1.0f, 1.0f, 1.0f};
    std::array<float, 3> Direction = {0.0f, 0.0f, 0.0f};
};
struct PointLightParams
{
    std::array<float, 3> Position = {0.0f, 0.0f, 0.0f};

    float Constant = 1.0f;
    float Linear = 0.09f;
    float Quadratic = 0.032f;

    std::array<float, 3> Ambient = {0.2f, 0.2f, 0.2f};
    std::array<float, 3> Diffuse = {0.2f, 0.2f, 0.2f};
    std::array<float, 3> Specular = {1.0f, 1.0f, 1.0f};
};
struct SpotLightParams
{
    float CutOff =      std::cosf(radians(12.5f));
    float OuterCutOff = std::cosf(radians(15.0f));

    float Constant = 1.0f;
    float Linear = 0.09f;
    float Quadratic = 0.032f;

    std::array<float, 3> Ambient = {0.2f, 0.2f, 0.2f};
    std::array<float, 3> Diffuse = {0.2f, 0.2f, 0.2f};
    std::array<float, 3> Specular = {1.0f, 1.0f, 1.0f};
};
#endif
