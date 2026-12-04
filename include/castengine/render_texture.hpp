#pragma once

#include <stdint.h>
#include <string>

namespace CastEngine
{
    class ITexture
    {
    public:
        virtual ~ITexture() = default;

        virtual uint32_t GetWidth() const = 0;
        virtual uint32_t GetHeight() const = 0;
        virtual bool IsInitialised() const = 0;
        virtual void SetTextureName(const std::string& newName) = 0;
        virtual const std::string& GetTextureName() const = 0;
        virtual void Destroy() = 0;
    };
}
