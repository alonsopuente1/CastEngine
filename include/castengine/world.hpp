#pragma once

#include <memory>

#include "castengine/vec3d.hpp"

/* world.hpp

    interface for a world which a scene should implement for
    entities to be able to access data without dependance on
    main game/scene

    any scenes that inherit the IWorld interface should override
    the virtual functions so that entities can access needed data

*/

namespace CastEngine
{

    class Entity;
    class Map;
    class Texture;
    class EntityManager;
    class PhysicsWorld;
    class IWorld
    {

    public:

        virtual ~IWorld() = default;

        /// @brief spawns an entity into the entity manager of the derived scene
        /// @param ptr pointer to the created entity to move into entity manager
        virtual void SpawnEntity(std::unique_ptr<Entity>&& ptr) = 0;
        
        /// @return returns map of the derived scene
        virtual Map& GetMap() = 0;

        virtual PhysicsWorld& GetPhysicsWorld() = 0;

        virtual vec3d GetPlayerPos() const = 0;
        virtual vec3d GetPlayerDir() const = 0;
        virtual EntityManager& GetEntityManager() = 0;
    };

};