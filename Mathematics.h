#pragma once
#include <array>
#include <cmath>

struct ProjectionParameters
{
    float FOV = 45;
    float aspectRatio = 4.0f/3.0f;
    float near = 0.1f;
    float far = 100.0f;
};

std::array<float, 16> SRT(const std::array<float, 3>& scale, const std::array<float, 3>& rotation, const std::array<float, 3>& translation);
std::array<float, 16> scale (const std::array<float, 3>& Scale);
std::array<float, 16> scaleX(float scale);
std::array<float, 16> scaleY(float scale);
std::array<float, 16> scaleZ(float scale);
std::array<float, 16> rotate (const std::array<float, 3>& rotation);
std::array<float, 16> rotateX(float rotation);
std::array<float, 16> rotateY(float rotation);
std::array<float, 16> rotateZ(float rotation);
std::array<float, 16> translate (const std::array<float, 3>& translation);
std::array<float, 16> translateX(float translation);
std::array<float, 16> translateY(float translation);
std::array<float, 16> translateZ(float translation);

std::array<float, 16> Projection(float FOV, float aspectRatio, float near, float far);
std::array<float, 16> Projection(const ProjectionParameters& p);
std::array<float, 3> Normalize(const std::array<float, 3>& array3);
float dotProduct3(const std::array<float, 3>& array1, const std::array<float, 3>& array2);
std::array<float, 3> crossProduct3(const std::array<float, 3>& leftArray, const std::array<float, 3>& rightArray);

template<typename T, std::size_t N> std::array<T,N> operator+(const std::array<T,N>& leftArray, const std::array<T,N>& rightArray)
{
    std::array<T, N> result;
    for (std::size_t i = 0; i < N; i++)
    {
        result[i] = leftArray[i] + rightArray[i];
    }
    return result;
}
template<typename T, std::size_t N> std::array<T,N> operator-(const std::array<T,N>& leftArray, const std::array<T,N>& rightArray)
{
    std::array<T, N> result;
    for (std::size_t i = 0; i < N; i++)
    {
        result[i] = leftArray[i] - rightArray[i];
    }
    return result;
}
template<typename T, std::size_t N> std::array<T,N> operator*(const std::array<T,N>& leftArray, const std::array<T,N>& rightArray)
{
    std::array<T, N> result;
    for (std::size_t i = 0; i < N; i++)
    {
        result[i] = leftArray[i] * rightArray[i];
    }
    return result;
}
template<typename T, std::size_t N> std::array<T,N> operator/(const std::array<T,N>& leftArray, const std::array<T,N>& rightArray)
{
    std::array<T, N> result;
    for (std::size_t i = 0; i < N; i++)
    {
        result[i] = leftArray[i] / rightArray[i];
    }
    return result;
}

template<typename T, std::size_t N> std::array<T,N> operator+(const std::array<T,N>& leftArray, T scalar)
{
    std::array<T, N> result;
    for (std::size_t i = 0; i < N; i++) result[i] = leftArray[i] + scalar;
    return result;
}
template<typename T, std::size_t N> std::array<T,N> operator-(const std::array<T,N>& leftArray, T scalar)
{
    std::array<T, N> result;
    for (std::size_t i = 0; i < N; i++) result[i] = leftArray[i] - scalar;
    return result;
}
template<typename T, std::size_t N> std::array<T,N> operator*(const std::array<T,N>& leftArray, T scalar)
{
    std::array<T, N> result;
    for (std::size_t i = 0; i < N; i++) result[i] = leftArray[i] * scalar;
    return result;
}
template<typename T, std::size_t N> std::array<T,N> operator/(const std::array<T,N>& leftArray, T scalar)
{
    std::array<T, N> result;
    for (std::size_t i = 0; i < N; i++) result[i] = leftArray[i] / scalar;
    return result;
}

template<typename T, std::size_t N> void operator+=(std::array<T,N>& leftArray, const std::array<T,N>& rightArray) { for (std::size_t i = 0; i < N; i++) leftArray[i] += rightArray[i]; }
template<typename T, std::size_t N> void operator-=(std::array<T,N>& leftArray, const std::array<T,N>& rightArray) { for (std::size_t i = 0; i < N; i++) leftArray[i] -= rightArray[i]; }
template<typename T, std::size_t N> void operator*=(std::array<T,N>& leftArray, const std::array<T,N>& rightArray) { for (std::size_t i = 0; i < N; i++) leftArray[i] *= rightArray[i]; }
template<typename T, std::size_t N> void operator/=(std::array<T,N>& leftArray, const std::array<T,N>& rightArray) { for (std::size_t i = 0; i < N; i++) leftArray[i] /= rightArray[i]; }

template<typename T, std::size_t N> void operator+=(std::array<T,N>& leftArray, const T& scalar) { for (std::size_t i = 0; i < N; i++) leftArray[i] += scalar; }
template<typename T, std::size_t N> void operator-=(std::array<T,N>& leftArray, const T& scalar) { for (std::size_t i = 0; i < N; i++) leftArray[i] -= scalar; }
template<typename T, std::size_t N> void operator*=(std::array<T,N>& leftArray, const T& scalar) { for (std::size_t i = 0; i < N; i++) leftArray[i] *= scalar; }
template<typename T, std::size_t N> void operator/=(std::array<T,N>& leftArray, const T& scalar) { for (std::size_t i = 0; i < N; i++) leftArray[i] /= scalar; }

float dotProduct3(const std::array<float, 3>& leftArray, const std::array<float, 3>& rightArray);
std::array<float, 3> crossProduct3(const std::array<float, 3>& leftArray, const std::array<float, 3>&  rightArray);

template<typename T> T radians(T degrees) { return degrees * 3.14159265f / 180.0f; }
template<typename T> T degrees(T radians) { return radians * 180.0f / 3.14159265f; }
