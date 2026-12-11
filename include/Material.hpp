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
        bool hasSpecularMap = false;
        bool hasEmissionTexture = false;

        bool hasColor = false;
        float specularPow = 60;

        std::shared_ptr<Shader> shader;
        
        std::optional<Image*> image, specularMap, emissionTexture;
        vector3 color = vector3(1.0, 0.0, 1.0);

        Material(std::shared_ptr<Shader> pShader) : shader(pShader) {};
        Material(std::shared_ptr<Shader> pShader, Image *pImage) : shader(pShader), image(pImage), hasImage(true) {};
        Material(std::shared_ptr<Shader> pShader, Image *pImage, Image *pSpecularImage) : shader(pShader), image(pImage), hasImage(true), specularMap(pSpecularImage), hasSpecularMap(true) {};
        Material(std::shared_ptr<Shader> pShader, Image *pImage, Image *pSpecularImage, Image *pEmissionTexture) : shader(pShader), image(pImage), hasImage(true), specularMap(pSpecularImage), hasSpecularMap(true), emissionTexture(pEmissionTexture), hasEmissionTexture(true) {};
        Material(std::shared_ptr<Shader> pShader, Image *pImage, vector3 pColor) : shader(pShader), image(pImage), color(pColor), hasColor(true), hasImage(true) {};

        void applyUniforms();

};