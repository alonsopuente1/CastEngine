#include "castengine/charactercontroller.hpp"
#include "physicsinternal.hpp"
#include <Jolt/Physics/Collision/Shape/CapsuleShape.h>
#include <Jolt/Physics/Collision/Shape/RotatedTranslatedShape.h>

namespace CastEngine
{
    struct CharacterController::Impl
    {
        PhysicsWorld::Impl& world;
        JPH::Ref<JPH::CharacterVirtual> character;
        float halfHeight;
    };

    CharacterController::CharacterController(PhysicsWorld& world, float radius, float halfHeight, const vec3d& centre)
        : mImpl(new Impl{world.GetImpl(), nullptr, halfHeight})
    {
        // capsule as tall as your old AABB, shifted up so the character's position is its feet
        JPH::RefConst<JPH::Shape> shape = JPH::RotatedTranslatedShapeSettings(
            JPH::Vec3(0.f, halfHeight, 0.f), JPH::Quat::sIdentity(),
            new JPH::CapsuleShape(halfHeight - radius, radius)).Create().Get();

        JPH::Ref<JPH::CharacterVirtualSettings> settings = new JPH::CharacterVirtualSettings();
        settings->mShape = shape;
        settings->mMaxSlopeAngle = JPH::DegreesToRadians(45.f);

        const vec3d feet = centre - vec3d(0.f, halfHeight, 0.f);
        mImpl->character = new JPH::CharacterVirtual(settings, ToJolt(feet), JPH::Quat::sIdentity(),
                                                     &mImpl->world.system);
    }

    CharacterController::~CharacterController() = default;

    void CharacterController::SetVelocity(const vec3d& v) { mImpl->character->SetLinearVelocity(ToJolt(v * 1000.f)); }
    vec3d CharacterController::GetVelocity() const        { return FromJolt(mImpl->character->GetLinearVelocity()) * 0.001f; }
    bool CharacterController::IsOnGround() const
    { return mImpl->character->GetGroundState() == JPH::CharacterBase::EGroundState::OnGround; }

    vec3d CharacterController::GetCentre() const
    { return FromJolt(mImpl->character->GetPosition()) + vec3d(0.f, mImpl->halfHeight, 0.f); }
    void CharacterController::SetCentre(const vec3d& c)
    { mImpl->character->SetPosition(ToJolt(c - vec3d(0.f, mImpl->halfHeight, 0.f))); }

    void CharacterController::Update(float dtMs)
    {
        PhysicsWorld::Impl& w = mImpl->world;
        JPH::CharacterVirtual::ExtendedUpdateSettings ext;
        ext.mWalkStairsStepUp     = JPH::Vec3(0.f, 0.3f, 0.f);    // walk up anything up to 0.3 units
        ext.mStickToFloorStepDown = JPH::Vec3(0.f, -0.3f, 0.f);   // stay grounded walking down steps
        mImpl->character->ExtendedUpdate(dtMs / 1000.f, w.system.GetGravity(), ext,
            w.system.GetDefaultBroadPhaseLayerFilter(Layers::MOVING),
            w.system.GetDefaultLayerFilter(Layers::MOVING),
            {}, {}, w.tempAllocator);
    }
}