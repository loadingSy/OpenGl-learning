#include "Mesh.hpp"
#include <memory>

struct FloatAttribSpec
{
    int location;
    int components;
    bool enabled = true;
};


void linkFloatAttributes(std::shared_ptr<Mesh> mesh, std::initializer_list<FloatAttribSpec> attribs);