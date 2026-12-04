#pragma once
#include "Image.hpp"
#include "Material.hpp"
#include "Object.hpp"
#include <string>
#include <utility>

enum class ObjectFlags : std::uint32_t {
    None  = 0u,
    Color = 1u << 0,
    Image = 1u << 1,
    Lit   = 1u << 2,
};

constexpr ObjectFlags operator|(ObjectFlags a, ObjectFlags b) noexcept {
    return static_cast<ObjectFlags>(
        static_cast<std::uint32_t>(a) | static_cast<std::uint32_t>(b)
    );
}

constexpr ObjectFlags operator&(ObjectFlags a, ObjectFlags b) noexcept {
    return static_cast<ObjectFlags>(
        static_cast<std::uint32_t>(a) & static_cast<std::uint32_t>(b)
    );
}

constexpr bool hasFlag(ObjectFlags value, ObjectFlags flag) noexcept {
    return (value & flag) != ObjectFlags::None;
}

class Box
{
    public:
    Object obj;
    
    std::string name;

    Material material;

    bool hasImage = false;
    bool isLit = false; 
    bool hasColor = false;

    Box(Object &&pObj, Material pMaterial, ObjectFlags flags = ObjectFlags::None) : obj(std::move(pObj)), name("Box"), material(pMaterial) 
    {
        hasImage = hasFlag(flags, ObjectFlags::Image);
        isLit = hasFlag(flags, ObjectFlags::Lit);
        hasColor = hasFlag(flags, ObjectFlags::Color);

        material.shader = obj.shader;

        material.hasColor = hasColor;
        material.hasImage = hasImage;
        
        // if(hasImage)
            
        // if(isLit)
            
    }

};