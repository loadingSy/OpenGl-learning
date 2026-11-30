#include "Mesh.hpp"
#include <memory>

struct AttribSpec
{
    int location;
    int components;
    bool enabled = true;
};


void linkFloatAttributes(std::shared_ptr<Mesh> mesh, std::initializer_list<AttribSpec> attribs);