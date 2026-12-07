#pragma once

#include <string>
#include <vector>
#include <fstream>

#include "castengine/vec2d.hpp"
#include "castengine/vec3d.hpp"

namespace CastEngine
{

    class Map
    {
    public:

        struct Cube
        {
            vec3d position;
            vec3d size;
            int textureIndex;
            int cellX;
            int cellZ;
        };

        struct RayHit
        {
            vec3d point{};
            float distance = 0.f;
            int textureIndex = 0;
        };

        /// @brief stores extra information from the map
        struct LoadArgs
        {
            // start position of player in the map
            vec3d startPos;

            float maxSpeed;
            float rotateSpeed;

            // true if map loaded successfully
            bool success;

            // spawn positions of enemies
            std::vector<vec3d> enemySpawnPos;
        };

    private:
        std::vector<Cube> mCubes;
        int mWidth = 0;
        int mHeight = 0;
        std::string mFilePath;

    public:

        /// @return -1 if index out of bounds
        int operator[] (int i) const;
        int GetCellValue(int x, int z) const;
        bool IntersectsWalls(const vec3d& minimum, const vec3d& maximum) const;
        bool RayCast(const vec3d& origin, vec3d direction, RayHit& hit) const;
        const std::vector<Cube>& GetCubes() const { return mCubes; }

        bool LoadMap(const std::string& pFilePath, LoadArgs& args);

        inline int GetWidth() const { return mWidth; }
        inline int GetHeight() const { return mHeight; }

        float SweepY(const vec3d& minimum, const vec3d& maximum, float dy) const;

        struct RayCastDesc
        {
            enum
            {
                RAY_HIT_NONE = -1,
                RAY_HIT_VERTICAL = 0,
                RAY_HIT_HORIZONTAL = 1
            } side;

            vec2d pointOfCollision;
            float perpWallDist;
        };

        /// @brief performs a raycast from given point and direction
        /// @param origin origin of ray
        /// @param dir direction of ray
        /// @param desc collision description of raycast
        /// @return the value of the wall that the ray hit. -1 if ray didnt hit any wall
        int WallRayCast(const vec2d& origin, vec2d dir, RayCastDesc& desc) const;

        Map();

        void Destroy();

        void print();

    };

};