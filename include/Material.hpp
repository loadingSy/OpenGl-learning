#pragma once
#include "Image.hpp"
#include <memory>
#include <optional>
#include "Shader.hpp"
#include "Vector.hpp"

class Material
{
    public:
        bool hasImage = false;
        bool hasColor = false;
        float ambient = 0.2;
        float specularPow = 60;

        std::shared_ptr<Shader> shader;
        
        std::optional<Image*> image;
        vector3 color = vector3(1.0, 0.0, 1.0);

        Material(std::shared_ptr<Shader> pShader) : shader(pShader) {};
        Material(std::shared_ptr<Shader> pShader, Image *pImage) : shader(pShader), image(pImage), hasImage(true) {};
        Material(std::shared_ptr<Shader> pShader, Image *pImage, vector3 pColor) : shader(pShader), image(pImage), color(pColor), hasColor(true), hasImage(true) {};

        void applyUniforms();

};