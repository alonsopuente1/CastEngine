#include "castengine/entity.hpp"

#include "castengine/world.hpp"

void CastEngine::Entity::AttemptMove(const vec3d& newPos)
{
    const vec3d halfExtents(mRadius, mHalfHeight, mRadius);
    const auto canMoveTo = [&](const vec3d& position)
    {
        return !mWorld.IsWall(position - halfExtents, position + halfExtents);
    };

    vec3d candidate = mPos;
    candidate.x = newPos.x;
    if(canMoveTo(candidate))
        mPos.x = candidate.x;

    candidate = mPos;
    candidate.z = newPos.z;
    if(canMoveTo(candidate))
        mPos.z = candidate.z;

    candidate = mPos;
    candidate.y = newPos.y;
    if(canMoveTo(candidate))
        mPos.y = candidate.y;
    }