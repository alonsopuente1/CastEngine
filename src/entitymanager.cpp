#include "castengine/entitymanager.hpp"

#include "castengine/map.hpp"
#include "castengine/entity.hpp"

#include <algorithm>
#include <cfloat>

namespace CastEngine
{
    std::vector<EntityManager::Collision> EntityManager::DetectCollisions()
    {
        std::vector<Collision> output;

        int numEnts = mEntities.size();

        for(int i = 0; i < numEnts; i++)
        {
            for(int j = i + 1; j < numEnts; j++)
            {
                if(CheckCollision(*mEntities.at(i).get(), *mEntities.at(j).get()))
                    output.push_back({mEntities.at(i).get(), mEntities.at(j).get()});
            }
        }

        return output;
    }

    bool EntityManager::CheckCollision(Entity &ent1, Entity &ent2)
    {
        return ent1.GetRadius() + ent2.GetRadius() > (ent1.GetPos() - ent2.GetPos()).GetMagnitude();
    }

    const std::vector<std::unique_ptr<Entity>> &EntityManager::GetEntities() const
    {
        return mEntities;
    }

    void EntityManager::UpdateEntities(float dtMs)
    {
    
        // update the entities state, resolves wall collisions as well
        for(std::unique_ptr<Entity>& ent : mEntities)
        {
            ent->Update(dtMs);
        }
    
        // now resolve resolve collision with other entities
        std::vector<Collision> collisions = DetectCollisions();

        if(collisions.empty())
            return;
        
        for(Collision& col : collisions)
        {
            col.a->OnCollision(*col.b);
            col.b->OnCollision(*col.a);
        }
        
    }

    void EntityManager::DrawEntities(RenderingContext& render)
    {
        for(std::unique_ptr<Entity>& ent : mEntities)
            ent.get()->Draw(render);   
    }

    std::pair<Entity*, float> EntityManager::RayCast(
        const vec3d& origin, vec3d dir, float maxDist)
    {
        dir.Normalise();

        Entity* best = nullptr;
        float bestDist = FLT_MAX;

        const float hitRadius = 0.6f;

        for(const std::unique_ptr<Entity>& ent : mEntities)
        {
            Entity* rawEnt = ent.get();
            if(!rawEnt->IsAlive())
                continue;
            
            vec3d toEnt = rawEnt->GetPos() - origin;

            const float distanceAlongRay = toEnt.DotProduct(dir);

            if(distanceAlongRay <= 0.0f || distanceAlongRay >= maxDist)
                continue;

            const vec3d closestPoint = origin + dir * distanceAlongRay;
            const float perpDist = (closestPoint - rawEnt->GetPos()).GetMagnitude();

            if(perpDist <= hitRadius + rawEnt->GetRadius()
                && distanceAlongRay < bestDist)
            {
                bestDist = distanceAlongRay;
                best = rawEnt;
            }
        }

        if(best)
            return {best, bestDist};

        return {nullptr, 0.0f};
    }

    void EntityManager::RemoveIf(std::function<bool(std::unique_ptr<Entity>&)> pFunc)
    {
        mEntities.erase(std::remove_if(
            mEntities.begin(), mEntities.end(), 
            pFunc
            ), mEntities.end()); //mEntities,
    }
};
