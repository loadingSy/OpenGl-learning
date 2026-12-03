#include "Object.hpp"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/euler_angles.hpp>

void Object::changePos(const glm::vec3 movementVector)
{
    position += movementVector;
}
void Object::changePos(const vector3 movementVector)
{
    position += movementVector;
}

void Object::changeRotation(const float yawRotation, const float pitchRotation, const float rollRotation)
{
    rotation.x += yawRotation;
    rotation.y += pitchRotation;
    rotation.z += rollRotation;
}

void Object::changeRotation(const vector3 rotation)
{
    this->rotation += rotation;
}



glm::mat4 Object::getModelMatrix()
{
    glm::mat4 matrix = glm::translate(glm::mat4(1.0f), position);
    matrix *= glm::yawPitchRoll(glm::radians(rotation.y), glm::radians(rotation.x), glm::radians(rotation.z));;
    matrix *= glm::scale(glm::mat4(1), glm::vec3(scale));
    return matrix;
}

void Object::render( glm::mat4 view,  glm::mat4 projection)
{
    view = glm::mat4(view);
    projection = glm::mat4(projection);
    shader->setUniform("view", view, true);
    shader->setUniform("projection", projection);
    shader->setUniform("model", getModelMatrix());
    glDrawElements(GL_TRIANGLES, mesh->getIsize()/sizeof(GLuint), GL_UNSIGNED_INT, 0);
    
}


