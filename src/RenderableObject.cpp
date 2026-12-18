#include "RenderableObject.hpp"

void RenderableObject::render( glm::mat4 view,  glm::mat4 projection)
{
    shader->setUniform("view", view, true);
    shader->setUniform("projection", projection);
    shader->setUniform("model", getModelMatrix());
    glm::mat3 normalMatrix = glm::mat3(glm::transpose(glm::inverse(getModelMatrix())));
    shader->setUniform("normalMatrix", normalMatrix);
    glDrawElements(GL_TRIANGLES, mesh->getIsize()/sizeof(GLuint), GL_UNSIGNED_INT, 0);
    
}