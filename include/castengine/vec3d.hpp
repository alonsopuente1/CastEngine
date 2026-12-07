#pragma once

#include <cmath>

struct vec3d
{
    float x = 0.f;
    float y = 0.f;
    float z = 0.f;

    vec3d() = default;
    explicit vec3d(float value) : x(value), y(value), z(value) {}
    vec3d(float xValue, float yValue, float zValue)
        : x(xValue), y(yValue), z(zValue) {}

    vec3d operator+(const vec3d& other) const
    {
        return {x + other.x, y + other.y, z + other.z};
    }

    vec3d operator-(const vec3d& other) const
    {
        return {x - other.x, y - other.y, z - other.z};
    }

    vec3d operator*(float scalar) const
    {
        return {x * scalar, y * scalar, z * scalar};
    }

    vec3d operator/(float scalar) const
    {
        return {x / scalar, y / scalar, z / scalar};
    }

    vec3d& operator+=(const vec3d& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    vec3d& operator-=(const vec3d& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;
        return *this;
    }

    vec3d& operator*=(float scalar)
    {
        x *= scalar;
        y *= scalar;
        z *= scalar;
        return *this;
    }

    vec3d& operator/=(float scalar)
    {
        x /= scalar;
        y /= scalar;
        z /= scalar;
        return *this;
    }

    bool operator==(const vec3d& other) const
    {
        return x == other.x && y == other.y && z == other.z;
    }

    bool operator!=(const vec3d& other) const
    {
        return !(*this == other);
    }

    float DotProduct(const vec3d& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    vec3d CrossProduct(const vec3d& other) const
    {
        return {y * other.z - z * other.y,
                z * other.x - x * other.z,
                x * other.y - y * other.x};
    }

    float GetMagnitude() const
    {
        return std::sqrt(DotProduct(*this));
    }

    float GetMagnitudeSquared() const
    {
        return DotProduct(*this);
    }

    void SetMagnitude(float magnitude)
    {
        const float currentMagnitude = GetMagnitude();
        if(currentMagnitude > 0.f)
            *this *= magnitude / currentMagnitude;
    }

    void Normalise()
    {
        SetMagnitude(1.f);
    }

    vec3d Normalised() const
    {
        vec3d result = *this;
        result.Normalise();
        return result;
    }

    void RotateAroundAxis(const vec3d& axis, float angle)
    {
        const float axisMagnitude = axis.GetMagnitude();
        if(axisMagnitude == 0.f)
            return;

        const vec3d normalisedAxis = axis / axisMagnitude;
        const float cosine = std::cos(angle);
        const float sine = std::sin(angle);
        *this = *this * cosine
            + normalisedAxis.CrossProduct(*this) * sine
            + normalisedAxis * (normalisedAxis.DotProduct(*this) * (1.f - cosine));
    }
};

inline vec3d operator*(float scalar, const vec3d& vector)
{
    return vector * scalar;
}
