#pragma once

#include "math/Vec3.hpp"

#include <array>
#include <cmath>

// Minimal column major 4x4 matrix, matching the OpenGL convention, with just
// the operations the renderer needs: perspective, lookAt and multiplication.
struct Mat4
{
    // Column major storage: m[column * 4 + row].
    std::array<float, 16> m{};

    static constexpr Mat4 identity()
    {
        Mat4 r;
        r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1.0f;
        return r;
    }

    static Mat4 perspective(float fovYRadians, float aspect, float zNear, float zFar)
    {
        const float f = 1.0f / std::tan(fovYRadians * 0.5f);
        Mat4 r;
        r.m[0]  = f / aspect;
        r.m[5]  = f;
        r.m[10] = (zFar + zNear) / (zNear - zFar);
        r.m[11] = -1.0f;
        r.m[14] = (2.0f * zFar * zNear) / (zNear - zFar);
        return r;
    }

    static Mat4 lookAt(const Vec3& eye, const Vec3& center, const Vec3& up)
    {
        const Vec3 f = (center - eye).normalized();
        const Vec3 s = f.cross(up).normalized();
        const Vec3 u = s.cross(f);

        Mat4 r = identity();
        r.m[0] = s.x;  r.m[4] = s.y;  r.m[8]  = s.z;
        r.m[1] = u.x;  r.m[5] = u.y;  r.m[9]  = u.z;
        r.m[2] = -f.x; r.m[6] = -f.y; r.m[10] = -f.z;
        r.m[12] = -s.dot(eye);
        r.m[13] = -u.dot(eye);
        r.m[14] =  f.dot(eye);
        return r;
    }

    constexpr Mat4 operator*(const Mat4& b) const
    {
        Mat4 r;
        for (int col = 0; col < 4; ++col)
        {
            for (int row = 0; row < 4; ++row)
            {
                float sum = 0.0f;
                for (int k = 0; k < 4; ++k)
                {
                    sum += m[static_cast<size_t>(k * 4 + row)]
                         * b.m[static_cast<size_t>(col * 4 + k)];
                }
                r.m[static_cast<size_t>(col * 4 + row)] = sum;
            }
        }
        return r;
    }
};
