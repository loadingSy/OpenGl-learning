#pragma once
#include "Image.hpp"
#include <glm/glm.hpp>
#include <memory>
#include "Shader.hpp"

class Material
{
    public:
        bool hasImage = false;
        bool hasColor = false;

        std::shared_ptr<Shader> shader;
        
        Image *image;
        glm::vec3 color = glm::vec3(1.0, 0.0, 1.0);




        void applyUniforms();

};