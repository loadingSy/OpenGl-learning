#pragma once
#include "VAO.hpp"
#include "VBO.hpp"
#include <vector>

struct AttribSpec
{
    int location;
    int components;
    bool enabled = true;
};


void linkFloatAttributes(VAO vao, VBO vbo, std::initializer_list<AttribSpec> attribs);
void linkFloatAttributes(VAO vao, VBO vbo, std::vector<AttribSpec> attribs);
void linkFloatAttributes(VAO *vao, VBO *vbo, std::initializer_list<AttribSpec> attribs);
void linkFloatAttributes(VAO *vao, VBO *vbo, std::vector<AttribSpec> attribs);