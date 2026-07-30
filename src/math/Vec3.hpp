#pragma once

#include <cmath>

// Minimal 3 component vector for the camera math. Header only on purpose,
// this project does not need a full math library.
struct Vec3
{
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    constexpr Vec3 operator-(const Vec3& o) const { return {x - o.x, y - o.y, z - o.z}; }
    constexpr Vec3 operator+(const Vec3& o) const { return {x + o.x, y + o.y, z + o.z}; }
    constexpr Vec3 operator*(float s) const { return {x * s, y * s, z * s}; }

    constexpr float dot(const Vec3& o) const { return x * o.x + y * o.y + z * o.z; }

    constexpr Vec3 cross(const Vec3& o) const
    {
        return {y * o.z - z * o.y,
                z * o.x - x * o.z,
                x * o.y - y * o.x};
    }

    Vec3 normalized() const
    {
        const float len = std::sqrt(x * x + y * y + z * z);
        if (len < 1e-8f)
        {
            return {0.0f, 0.0f, 0.0f};
        }
        return {x / len, y / len, z / len};
    }
};
