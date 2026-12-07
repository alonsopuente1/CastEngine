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
        vec2d mDir{};
        float mFov = M_PI / 2.f;
        float mPitch = 0.f;

        static constexpr float MaxPitch = 1.3f;

    public:

        Camera() = default;

        inline void SetDir(const vec2d& vec) { mDir = vec; }
        inline vec2d GetDir() const { return mDir; }

        inline const vec3d& GetPos() const { return mPos; }
        inline void SetPos(const vec3d& newPos) { mPos = newPos; }
        inline void Rotate(float ang) { mDir.Rotate(ang); }
        inline float GetPitch() const { return mPitch; }
        inline void SetPitch(float pitch) { mPitch = std::clamp(pitch, -MaxPitch, MaxPitch); }
        inline void RotatePitch(float angle) { SetPitch(mPitch + angle); }
        inline vec3d GetForward() const
        {
            const float horizontalScale = std::cos(mPitch);
            return {mDir.x * horizontalScale, std::sin(mPitch), mDir.y * horizontalScale};
        }

        inline float GetFOV() const { return mFov; }
        inline void SetFOV(float newFOV) { mFov = newFOV; }
    };

};