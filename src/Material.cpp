#include "Material.hpp"

void Material::applyUniforms()
{
    shader->use();
    shader->setUniform("mat.hasColor", hasColor);
    shader->setUniform("mat.hasImage", hasImage);

    if(hasColor)
        shader->setUniform("mat.tintColor", color);
    
    if(hasImage && image.has_value())
        shader->setUniform("mat.imageId", image.value()->slotId);
}