#include "Material.hpp"

void Material::applyUniforms()
{
    shader->use();
    shader->setUniform("hasColor", hasColor);
    shader->setUniform("hasImage", hasImage);
    shader->setUniform("tintColor", color);
    
    if(hasImage)
        shader->setUniform("textureId", image->slotId);

}