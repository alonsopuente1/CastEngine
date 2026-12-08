// CastEngine/src/physicsinternal.hpp
#pragma once
#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSettings.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/RayCast.h>
#include <Jolt/Physics/Collision/CastResult.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Character/CharacterVirtual.h>
#include <algorithm>
#include <thread>
#include <vector>
#include "castengine/physicsworld.hpp"

namespace CastEngine
{
    namespace Layers   { constexpr JPH::ObjectLayer STATIC = 0, MOVING = 1, COUNT = 2; }
    namespace BPLayers { constexpr JPH::BroadPhaseLayer STATIC(0), MOVING(1); constexpr JPH::uint COUNT = 2; }

    class BPLayerInterface final : public JPH::BroadPhaseLayerInterface
    {
    public:
        JPH::uint GetNumBroadPhaseLayers() const override { return BPLayers::COUNT; }
        JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer layer) const override
        { return layer == Layers::STATIC ? BPLayers::STATIC : BPLayers::MOVING; }
    };

    class ObjectVsBPFilter final : public JPH::ObjectVsBroadPhaseLayerFilter
    {
    public:
        bool ShouldCollide(JPH::ObjectLayer a, JPH::BroadPhaseLayer b) const override
        { return a == Layers::MOVING || b == BPLayers::MOVING; }
    };

    class ObjectPairFilter final : public JPH::ObjectLayerPairFilter
    {
    public:
        bool ShouldCollide(JPH::ObjectLayer a, JPH::ObjectLayer b) const override
        { return a == Layers::MOVING || b == Layers::MOVING; }    // static never hits static
    };

    inline JPH::Vec3 ToJolt(const vec3d& v)  { return JPH::Vec3(v.x, v.y, v.z); }
    inline vec3d FromJolt(JPH::Vec3Arg v)    { return vec3d(v.GetX(), v.GetY(), v.GetZ()); }

    struct PhysicsWorld::Impl
    {
        BPLayerInterface bpLayers;
        ObjectVsBPFilter objVsBp;
        ObjectPairFilter objPair;
        JPH::TempAllocatorImpl tempAllocator{10 * 1024 * 1024};
        JPH::JobSystemThreadPool jobSystem{JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers,
            std::max(1, static_cast<int>(std::thread::hardware_concurrency()) - 1)};
        JPH::PhysicsSystem system;
        std::vector<JPH::BodyID> staticBodies;
    };
}