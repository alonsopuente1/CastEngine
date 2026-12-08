#include "physicsinternal.hpp"

#include "castengine/map.hpp"

namespace CastEngine
{
    static void InitJoltOnce()
    {
        static bool done = false;
        if(done) return;
        JPH::RegisterDefaultAllocator();
        JPH::Factory::sInstance = new JPH::Factory();
        JPH::RegisterTypes();
        done = true;
    }

    PhysicsWorld::PhysicsWorld()
    {
        InitJoltOnce();                       // must run before Impl allocates anything
        mImpl = std::make_unique<Impl>();
        mImpl->system.Init(2048, 0, 2048, 2048, mImpl->bpLayers, mImpl->objVsBp, mImpl->objPair);
        mImpl->system.SetGravity(JPH::Vec3(0.f, -gravity, 0.f));
    }

    PhysicsWorld::~PhysicsWorld()
    {
        JPH::BodyInterface& bodies = mImpl->system.GetBodyInterface();
        for(const JPH::BodyID& id : mImpl->staticBodies)
        {
            bodies.RemoveBody(id);
            bodies.DestroyBody(id);
        }
    }

    void PhysicsWorld::Step(float dtMs)
    {
        mImpl->system.Update(dtMs / 1000.f, 1, &mImpl->tempAllocator, &mImpl->jobSystem);
    }

    void PhysicsWorld::BuildStaticWorld(const Map& map)
    {
        JPH::BodyInterface& bodies = mImpl->system.GetBodyInterface();
        for(const JPH::BodyID& id : mImpl->staticBodies) { bodies.RemoveBody(id); bodies.DestroyBody(id); }
        mImpl->staticBodies.clear();

        const auto addBox = [&](const vec3d& centre, const vec3d& size)
        {
            JPH::BodyCreationSettings settings(new JPH::BoxShape(ToJolt(size * 0.5f)), ToJolt(centre),
                JPH::Quat::sIdentity(), JPH::EMotionType::Static, Layers::STATIC);
            mImpl->staticBodies.push_back(bodies.CreateAndAddBody(settings, JPH::EActivation::DontActivate));
        };

        for(const Map::Cube& cube : map.GetCubes())
            addBox(cube.position, cube.size);

        mImpl->system.OptimizeBroadPhase();   // once after adding many static bodies
    }

    bool PhysicsWorld::RayCast(const vec3d& origin, const vec3d& dir, float maxDist, PhysicsRayHit& hit) const
    {
        vec3d d = dir;
        d.Normalise();
        const JPH::RRayCast ray(ToJolt(origin), ToJolt(d * maxDist));   // Jolt's ray direction includes its length
        JPH::RayCastResult result;
        if(!mImpl->system.GetNarrowPhaseQuery().CastRay(ray, result,
                JPH::SpecifiedBroadPhaseLayerFilter(BPLayers::STATIC),
                JPH::SpecifiedObjectLayerFilter(Layers::STATIC)))
            return false;

        hit.distance = result.mFraction * maxDist;
        hit.point = FromJolt(ray.GetPointOnRay(result.mFraction));
        return true;
    }
}