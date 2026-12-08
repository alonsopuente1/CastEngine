#pragma once

#include "castengine/vec3d.hpp"
#include "castengine/charactercontroller.hpp"

namespace CastEngine
{
    class IWorld;
    class RenderingContext;
    class Entity
    {

    protected:

        IWorld& mWorld;
        
        vec3d mAcc{};
        vec3d mVel{};
        vec3d mPos{};

        vec3d mDir{0.f, 0.f, 1.f};

        float mRadius = 0.3f;
        float mHalfHeight = 0.5f;

        bool mAlive = true;

        std::unique_ptr<CharacterController> mController;

        void SyncFromController();

    public:

        Entity(IWorld& pWorld) : mWorld(pWorld) {}
        virtual ~Entity() = default;

        virtual void Update(float dtMs) = 0;
        virtual void Draw(RenderingContext& render) = 0;
        
        inline bool IsAlive() const { return mAlive; }
        inline void Destroy() { mAlive = false; }

        virtual void OnCollision(Entity& other) {(void)other;}

        // resolves wall collision with map in the world
        void AttemptMove(const vec3d& newPos);

        void EnableController();

        // transform
        inline void AddPos(const vec3d& pos) { mPos += pos; if(mController) mController->SetCentre(mPos); }
        inline void SetPos(const vec3d& pos) { mPos = pos; if(mController) mController->SetCentre(mPos); }
        inline const vec3d& GetPos() const { return mPos; }

        inline void AddVel(const vec3d& vel) { mVel += vel; }
        inline void SetVel(const vec3d& vel) { mVel = vel; }
        inline const vec3d& GetVel() const { return mVel; }

        inline void AddAcc(const vec3d& acc) { mAcc += acc; }
        inline void SetAcc(const vec3d& acc) { mAcc = acc; }
        inline const vec3d& GetAcc() const { return mAcc; }

        inline void SetDir(const vec3d& dir) { mDir = dir; }
        inline const vec3d& GetDir() const { return mDir; }
        inline void RotatePitch(float angle) { mDir.y += angle; }
        inline void RotateYaw(float angle) { mDir.x += angle; }

        inline float GetRadius() const { return mRadius; }
        inline void SetRadius(const float& newRadius) { mRadius = newRadius; }
        inline float GetHalfHeight() const { return mHalfHeight; }
        inline void SetHalfHeight(float halfHeight) { mHalfHeight = halfHeight; }
    };

    template <typename T>
    inline bool IsBaseEntity(const Entity* ent) { return dynamic_cast<const T*>(ent) != nullptr; }

};