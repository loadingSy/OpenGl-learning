#include "Object.hpp"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/euler_angles.hpp>

void Object::changePos(const glm::vec3 movementVector)
{
    transform.position += movementVector;
}
void Object::changePos(const vector3 movementVector)
{
    transform.position += movementVector;
}

void Object::changeRotation(const float yawRotation, const float pitchRotation, const float rollRotation)
{
    transform.rotation.x += yawRotation;
    transform.rotation.y += pitchRotation;
    transform.rotation.z += rollRotation;
}

void Object::changeRotation(const vector3 rotation)
{
    this->transform.rotation += rotation;
}



glm::mat4 Object::getModelMatrix()
{
    glm::mat4 matrix = glm::translate(glm::mat4(1.0f), static_cast<glm::vec3>(transform.position));
    matrix *= glm::yawPitchRoll(glm::radians(transform.rotation.y), glm::radians(transform.rotation.x), glm::radians(transform.rotation.z));;
    matrix *= glm::scale(glm::mat4(1), glm::vec3(transform.scale));
    return matrix;
}

void Object::render( glm::mat4 view,  glm::mat4 projection)
{
    view = glm::mat4(view);
    projection = glm::mat4(projection);
    shader->setUniform("view", view, true);
    shader->setUniform("projection", projection);
    shader->setUniform("model", getModelMatrix());
    glm::mat3 normalMatrix = glm::mat3(glm::transpose(glm::inverse(getModelMatrix())));
    shader->setUniform("normalMatrix", normalMatrix);
    glDrawElements(GL_TRIANGLES, mesh->getIsize()/sizeof(GLuint), GL_UNSIGNED_INT, 0);
    
}


