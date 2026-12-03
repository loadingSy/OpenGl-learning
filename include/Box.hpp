#pragma once
#include "Image.hpp"
#include "Object.hpp"
#include <initializer_list>
#include <string>
#include <utility>
#include <vector>
#include "GlHelpers.hpp"

enum class ObjectFlags : std::uint32_t {
    None  = 0u,
    Image = 1u << 0,
    Lit   = 1u << 1,
    Color = 1u << 2,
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
    std::vector<AttribSpec> attribsList = 
    {
        {0, 3, true},
        {1, 3, false},
        {2, 2, false},
        {3, 3, false}
    };
    std::string name;

    Image image;
    bool hasImage = false;
    bool isLit = false; 
    bool hasColor = false;

    Box(Object &&pObj, ObjectFlags flags = ObjectFlags::None) : obj(std::move(pObj)), image(Image("", 0)), name("Box") 
    {
        hasImage = hasFlag(flags, ObjectFlags::Image);
        isLit = hasFlag(flags, ObjectFlags::Lit);
        hasColor = hasFlag(flags, ObjectFlags::Color);

        if(hasColor)
            attribsList[1].enabled = true;
        if(hasImage)
            attribsList[2].enabled = true;
    }

};