#include "Material.hpp"

void Material::applyUniforms()
{
    shader->use();
    shader->setUniform("mat.hasColor", hasColor);
    shader->setUniform("mat.hasImage", hasImage);
    shader->setUniform("mat.hasSpecularMap", hasSpecularMap);
    shader->setUniform("mat.hasEmissionTexture", hasEmissionTexture);

    if(hasColor)
        shader->setUniform("mat.tintColor", color);
    
    if(hasImage && image.has_value())
        shader->setUniform("mat.imageId", image.value()->slotId);

    if(hasSpecularMap && specularMap.has_value())
        shader->setUniform("mat.specularId", specularMap.value()->slotId);

    if(hasEmissionTexture && emissionTexture.has_value())
        shader->setUniform("mat.emissionId", emissionTexture.value()->slotId);

}