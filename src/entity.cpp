#include "castengine/entity.hpp"

#include "castengine/world.hpp"

void CastEngine::Entity::SyncFromController()
{
    if(!mController)
        return;
    mPos = mController->GetCentre();
    mVel = mController->GetVelocity();
}

void CastEngine::Entity::EnableController()
{
    mController = std::make_unique<CharacterController>(mWorld.GetPhysicsWorld(), mRadius, mHalfHeight, mPos);
}