#include "GlHelpers.hpp"

void linkFloatAttributes(VAO vao, VBO vbo, std::initializer_list<AttribSpec> attribs)
{
    int strideFloats = 0;
    for (const auto& attrib : attribs)
    {
        strideFloats += attrib.components;
    }

    int offsetFloats = 0;
    for (const auto& attrib : attribs)
    {
        if (attrib.enabled)
        {
            vao.linkAttribute(
                vbo.id,
                attrib.location,
                attrib.components,
                GL_FLOAT,
                strideFloats * static_cast<int>(sizeof(float)),
                reinterpret_cast<const void*>(static_cast<uintptr_t>(offsetFloats) * sizeof(float))
            );
        }
        offsetFloats += attrib.components;
    }
}

void linkFloatAttributes(VAO vao, VBO vbo, std::vector<AttribSpec> attribs)
{
    int strideFloats = 0;
    for (const auto& attrib : attribs)
    {
        strideFloats += attrib.components;
    }

    int offsetFloats = 0;
    for (const auto& attrib : attribs)
    {
        if (attrib.enabled)
        {
            vao.linkAttribute(
                vbo.id,
                attrib.location,
                attrib.components,
                GL_FLOAT,
                strideFloats * static_cast<int>(sizeof(float)),
                reinterpret_cast<const void*>(static_cast<uintptr_t>(offsetFloats) * sizeof(float))
            );
        }
        offsetFloats += attrib.components;
    }
}

void linkFloatAttributes(VAO *vao, VBO *vbo, std::initializer_list<AttribSpec> attribs)
{
    int strideFloats = 0;
    for (const auto& attrib : attribs)
    {
        strideFloats += attrib.components;
    }

    int offsetFloats = 0;
    for (const auto& attrib : attribs)
    {
        if (attrib.enabled)
        {
            vao->linkAttribute(
                vbo->id,
                attrib.location,
                attrib.components,
                GL_FLOAT,
                strideFloats * static_cast<int>(sizeof(float)),
                reinterpret_cast<const void*>(static_cast<uintptr_t>(offsetFloats) * sizeof(float))
            );
        }
        offsetFloats += attrib.components;
    }
}

void linkFloatAttributes(VAO *vao, VBO *vbo, std::vector<AttribSpec> attribs)
{
    int strideFloats = 0;
    for (const auto& attrib : attribs)
    {
        strideFloats += attrib.components;
    }

    int offsetFloats = 0;
    for (const auto& attrib : attribs)
    {
        if (attrib.enabled)
        {
            vao->linkAttribute(
                vbo->id,
                attrib.location,
                attrib.components,
                GL_FLOAT,
                strideFloats * static_cast<int>(sizeof(float)),
                reinterpret_cast<const void*>(static_cast<uintptr_t>(offsetFloats) * sizeof(float))
            );
        }
        offsetFloats += attrib.components;
    }
}