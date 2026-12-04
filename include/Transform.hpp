#pragma once
#include "Vector.hpp"



class Transform
{
    public:
      vector3 position = vector3(0);
      vector3 rotation = vector3(0);
      vector3 scale = vector3(1);

      Transform();
      Transform(const vector3 pos, const vector3 rot, const vector3 pScale) : position(pos), rotation(rot), scale(pScale) {};
      Transform(const Transform &other) = default;
      Transform(Transform &&other) noexcept = default;
      ~Transform() = default;


};