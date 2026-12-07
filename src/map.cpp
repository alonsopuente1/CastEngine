#include "castengine/map.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <cfloat>
#include <limits>

#include "castengine/logger.hpp"

namespace CastEngine
{
    int Map::operator[] (int i) const
    {
        if(i < 0 || i >= mWidth * mHeight || mWidth <= 0)
            return -1;

        return GetCellValue(i % mWidth, i / mWidth);
    }

    int Map::GetCellValue(int x, int z) const
    {
        if(x < 0 || x >= mWidth || z < 0 || z >= mHeight)
            return -1;

        for(const Cube& cube : mCubes)
        {
            if(cube.cellX == x && cube.cellZ == z)
                return cube.textureIndex;
        }
        return 0;
    }

    bool Map::IntersectsWalls(const vec3d& minimum, const vec3d& maximum) const
    {
        for(const Cube& cube : mCubes)
        {
            const vec3d cubeMinimum = cube.position - cube.size * 0.5f;
            const vec3d cubeMaximum = cube.position + cube.size * 0.5f;
            if(minimum.x < cubeMaximum.x && maximum.x > cubeMinimum.x
                && minimum.y < cubeMaximum.y && maximum.y > cubeMinimum.y
                && minimum.z < cubeMaximum.z && maximum.z > cubeMinimum.z)
                return true;
        }
        return false;
    }

    float Map::SweepY(const vec3d& minimum, const vec3d& maximum, float dy) const
    {
        if(dy == 0.f)
            return 0.f;

        float nearestDistance = std::numeric_limits<float>::max();
        for(const Cube& cube : mCubes)
        {
            const vec3d cubeMinimum = cube.position - cube.size * 0.5f;
            const vec3d cubeMaximum = cube.position + cube.size * 0.5f;

            if(minimum.x < cubeMaximum.x && maximum.x > cubeMinimum.x
                && minimum.z < cubeMaximum.z && maximum.z > cubeMinimum.z)
            {
                if(dy > 0.f)
                {
                    float distance = cubeMinimum.y - maximum.y;
                    if(distance >= 0.f && distance < nearestDistance)
                        nearestDistance = distance;
                }
                else
                {
                    float distance = cubeMaximum.y - minimum.y;
                    if(distance <= 0.f && distance > nearestDistance)
                        nearestDistance = distance;
                }
            }
        }

        return nearestDistance;
    }

    bool Map::RayCast(const vec3d& origin, vec3d direction, RayHit& hit) const
    {
        direction.Normalise();
        if(direction.GetMagnitude() == 0.f)
            return false;

        float nearestDistance = std::numeric_limits<float>::max();
        int nearestTexture = 0;
        for(const Cube& cube : mCubes)
        {
            const vec3d minimum = cube.position - cube.size * 0.5f;
            const vec3d maximum = cube.position + cube.size * 0.5f;
            const float origins[] = {origin.x, origin.y, origin.z};
            const float directions[] = {direction.x, direction.y, direction.z};
            const float lowerBounds[] = {minimum.x, minimum.y, minimum.z};
            const float upperBounds[] = {maximum.x, maximum.y, maximum.z};
            float entry = 0.f;
            float exit = nearestDistance;
            bool intersects = true;

            for(int axis = 0; axis < 3; ++axis)
            {
                if(std::abs(directions[axis]) < 0.000001f)
                {
                    if(origins[axis] < lowerBounds[axis] || origins[axis] > upperBounds[axis])
                    {
                        intersects = false;
                        break;
                    }
                    continue;
                }

                float nearDistance = (lowerBounds[axis] - origins[axis]) / directions[axis];
                float farDistance = (upperBounds[axis] - origins[axis]) / directions[axis];
                if(nearDistance > farDistance)
                    std::swap(nearDistance, farDistance);
                entry = std::max(entry, nearDistance);
                exit = std::min(exit, farDistance);
                if(entry > exit)
                {
                    intersects = false;
                    break;
                }
            }

            if(intersects && exit >= 0.f && entry < nearestDistance)
            {
                nearestDistance = entry;
                nearestTexture = cube.textureIndex;
            }
        }

        if(nearestTexture == 0)
            return false;
        hit.distance = nearestDistance;
        hit.point = origin + direction * nearestDistance;
        hit.textureIndex = nearestTexture;
        return true;
    }

    bool Map::LoadMap(const std::string& pFilePath, Map::LoadArgs& args)
    {
        std::fstream file(pFilePath);
        args.success = false;

        if(!file.is_open())
        {
            LogMsgf(ERROR, "failed to open file at path '%s'", pFilePath.c_str());
            return false;
        }

        mCubes.clear();
        mWidth = 0;
        mHeight = 0;
        args = {};
        mFilePath = pFilePath;

        int lineNum = 0;
        std::string currentLine = "";
        while(std::getline(file, currentLine))
        {
            lineNum++;
            std::stringstream stream;
            stream << currentLine;

            std::string firstToken = "";
            stream >> firstToken;

            if(firstToken.empty() || firstToken[0] == '#' || firstToken[0] == '\n' || firstToken[0] == '\r')
                continue;
            
            if(firstToken == "mapdim")
            {
                stream >> mWidth >> mHeight;

                if(mWidth <= 0 || mHeight <= 0)
                {
                    LogMsgf(ERROR, "Invalid map dimensions in map file '%s' on line %i", pFilePath.c_str(), lineNum);
                    Destroy();
                    return false;
                }

                continue;
            }

            if(firstToken == "mapstart")
            {
                for(int y = 0; y < mHeight; y++)
                {
                    std::getline(file, currentLine);
                    lineNum++;
                    if(static_cast<int>(currentLine.length()) != mWidth)
                    {
                        LogMsgf(ERROR, "map width doesnt match set dimensions. in file '%s' on line %i", pFilePath.c_str(), lineNum);
                        return false;
                    }

                    for(int x = 0; x < mWidth; x++)
                    {
                        if(currentLine[x] < '0' || currentLine[x] > '9')
                        {
                            LogMsgf(ERROR, "invalid character '%c' on line %i in map data. in file '%s'", currentLine[x], lineNum, pFilePath.c_str());
                            return false;
                        }

                        const int textureIndex = currentLine[x] - '0';
                        if(textureIndex > 0)
                        {
                            mCubes.push_back({
                                {static_cast<float>(x) + 0.5f, 0.5f, 
                                 static_cast<float>(y) + 0.5f},
                                {1.f, 1.f, 1.f}, textureIndex, x, y
                            });
                        }
                    }
                }

                continue;
            }

            if(firstToken == "cube")
            {
                Cube cube{};
                if(!(stream >> cube.position.x >> cube.position.y >> cube.position.z
                            >> cube.size.x >> cube.size.y >> cube.size.z >> cube.textureIndex)
                    || cube.size.x <= 0.f || cube.size.y <= 0.f || cube.size.z <= 0.f
                    || cube.textureIndex <= 0
                    || !std::isfinite(cube.position.x) || !std::isfinite(cube.position.y)
                    || !std::isfinite(cube.position.z) || !std::isfinite(cube.size.x)
                    || !std::isfinite(cube.size.y) || !std::isfinite(cube.size.z))
                {
                    LogMsgf(ERROR, "invalid cube on line %i in map file '%s'",
                            lineNum, pFilePath.c_str());
                    return false;
                }
                cube.cellX = -1;
                cube.cellZ = -1;
                mCubes.push_back(cube);
                continue;
            }

            if(firstToken == "playerstart")
            {
                stream >> args.startPos.x >> args.startPos.z;
                args.startPos.y = 0.5f;
                continue;
            }

            if(firstToken == "playermaxspeed")
            {
                stream >> args.maxSpeed;
                continue;
            }

            if(firstToken == "playerrotatespeed")
            {
                stream >> args.rotateSpeed;
                continue;
            }

            if(firstToken == "enemyspawn")
            {
                vec3d spawnPos;
                stream >> spawnPos.x >> spawnPos.z;
                spawnPos.y = 0.5f;
                if(spawnPos.x < 0 || spawnPos.z < 0)
                {
                    LogMsgf(ERROR, "invalid spawn position for enemy. pos - x: %f z: %f", spawnPos.x, spawnPos.z);
                    return false;
                }

                args.enemySpawnPos.push_back(spawnPos);
                continue;
            }

            // if execution reaches here, none of the token checks have 
            // been triggered therefore its an unrecognised token
            LogMsgf(ERROR, "unrecognised token in map file on line %i. token: '%s'", lineNum, firstToken.c_str());
            return false;
        }

        mCubes.push_back({{mWidth * 0.5f, -0.5f, mHeight * 0.5f}, {static_cast<float>(mWidth), 1.f, static_cast<float>(mHeight)}, 1, -1, -1});

        file.close();
        args.success = true;
        return true;
    }

    int Map::WallRayCast(const vec2d& origin, vec2d dir, RayCastDesc &desc) const
    {
        int mapX = static_cast<int>(origin.x);
        int mapY = static_cast<int>(origin.y);

        vec2d sideDist;
        vec2d deltaDist;
        // dir.Normalise();

        deltaDist.x = (dir.x == 0) ? FLT_MAX : fabs(1.f / dir.x);
        deltaDist.y = (dir.y == 0) ? FLT_MAX : fabs(1.f / dir.y);
        
        int wallVal = 0;

        int stepX = 0;
        int stepY = 0;


        desc.side = RayCastDesc::RAY_HIT_NONE;

        if(dir.x < 0)
        {
            stepX = -1;
            sideDist.x = (origin.x - mapX) * deltaDist.x;
        }
        else
        {
            stepX = 1;
            sideDist.x = (mapX + 1.0f - origin.x) * deltaDist.x;
        }

        if(dir.y < 0)
        {
            stepY = -1;
            sideDist.y = (origin.y - mapY) * deltaDist.y;
        }
        else
        {
            stepY = 1;
            sideDist.y = (mapY + 1.0f - origin.y) * deltaDist.y;
        }

        while(true)
        {
            if(sideDist.x < sideDist.y)
            {
                sideDist.x += deltaDist.x;
                mapX += stepX;
                desc.side = RayCastDesc::RAY_HIT_VERTICAL;
            }
            else
            {
                sideDist.y += deltaDist.y;
                mapY += stepY;
                desc.side = RayCastDesc::RAY_HIT_HORIZONTAL;
            }

            if(mapX < 0 || mapX >= mWidth || mapY < 0 || mapY >= mHeight)
                wallVal = -1;
            else
                wallVal = (*this)[mapY * mWidth + mapX];

            if(wallVal > 0) 
            {
                if(desc.side == RayCastDesc::RAY_HIT_HORIZONTAL)
                    desc.perpWallDist = sideDist.y - deltaDist.y;
                else
                    desc.perpWallDist = sideDist.x - deltaDist.x;
                return wallVal;
            }
            // ray ended up out of bounds of map cells 
            else if(wallVal < 0)
            {
                desc.side = RayCastDesc::RAY_HIT_NONE;
                desc.pointOfCollision = vec2d(0.f);
                return -1;
            }
        }

        // execution should never reach here
    }

    Map::Map() : mFilePath("")
    {

    }

    void Map::Destroy()
    {
        mCubes.clear();

        mWidth = 0;
        mHeight = 0;

        mFilePath = "";
    }

    void Map::print()
    {
        for(int y = 0; y < mHeight; y++)
        {
            for (int x = 0; x < mWidth; x++)
            {
                std::cout << GetCellValue(x, y);
            }
            std::cout << '\n';
        }
    }
};