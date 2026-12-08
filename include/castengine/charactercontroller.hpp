#pragma once
#include <memory>
#include "castengine/vec3d.hpp"

namespace CastEngine
{
    class PhysicsWorld;

    class CharacterController
    {
    public:
        CharacterController(PhysicsWorld& world, float radius, float halfHeight, const vec3d& centre);
        ~CharacterController();

        void  SetVelocity(const vec3d& velPerMs);
        vec3d GetVelocity() const;
        bool  IsOnGround() const;

        void  Update(float dtMs);              // moves, walks up stairs, sticks to floors going down
        vec3d GetCentre() const;
        void  SetCentre(const vec3d& centre);  // teleport

    private:
        struct Impl;
        std::unique_ptr<Impl> mImpl;
    };
}