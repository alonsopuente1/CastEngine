#pragma once

#include "castengine/vec2d.hpp"
#include "castengine/vec3d.hpp"

#include <algorithm>

namespace CastEngine
{
    class Camera
    {
    
    private:

        vec3d mPos{};
        // angle stored in radians
        vec3d mDir{};
        // 90 degrees in radians. Written out instead of M_PI / 2: M_PI is not
        // part of standard C++, and MinGW only defines it in some cases.
        float mFov = 1.57079632679489661923f;

    public:

        Camera() = default;

        inline void SetDir(const vec3d& vec) { mDir = vec; }
        inline vec3d GetDir() const { return mDir; }

        inline const vec3d& GetPos() const { return mPos; }
        inline void SetPos(const vec3d& newPos) { mPos = newPos; }

        inline float GetFOV() const { return mFov; }
        inline void SetFOV(float newFOV) { mFov = newFOV; }
    };

};