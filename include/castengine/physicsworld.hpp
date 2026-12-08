#pragma once

#include <memory>
#include "castengine/vec3d.hpp"

namespace CastEngine
{
    class Map;

    struct PhysicsRayHit { vec3d point{}; float distance = 0.f; };

    class PhysicsWorld
    {

    public:

        static constexpr float gravity = 13.f;

        PhysicsWorld();
        ~PhysicsWorld();

        void Step(float dtMs);
        void BuildStaticWorld(const Map& map);
        bool RayCast(const vec3d& origin, const vec3d& dir, float maxDist, PhysicsRayHit& hit) const;

        struct Impl;
        Impl& GetImpl() { return *mImpl; }

    private:

        std::unique_ptr<Impl> mImpl;

    };
}