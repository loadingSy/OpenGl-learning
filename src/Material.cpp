#include "Material.hpp"
#include <iostream>

void Material::applyUniforms()
{
    shader->use();
    shader->setUniform("hasColor", hasColor);
    shader->setUniform("hasImage", hasImage);

    if(hasColor)
        shader->setUniform("tintColor", color);
    
    if(hasImage && image.has_value())
        shader->setUniform("textureId", image.value()->slotId);

}