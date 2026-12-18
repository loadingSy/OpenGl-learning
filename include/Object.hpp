#pragma once
#include <cstdio>
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Vector.hpp"
#include "Transform.hpp"

class Object
{

    public:
        Transform transform{vector3(0), vector3(0), vector3(1)};

        Object(){}; 
        Object(Transform pTransform) : transform(pTransform) {}; 

        /*Pure Transformation with no Speed, Great for setting Positions*/
        void changePos(const glm::vec3 movementVector);
        /*Pure Transformation with no Speed, Great for setting Positions*/
        void changePos(const vector3 movementVector);

        /*Pure rotation with N angles yaw, pitch, roll*/
        void changeRotation(const float yawRotation, const float pitchRotation, const float rollRotation);
        /*Pure rotation with N angles yaw, pitch, roll*/
        void changeRotation(const vector3 rotation);

        glm::mat4 getModelMatrix();

        
        
        
        private:
        
};