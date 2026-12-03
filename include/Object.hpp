#pragma once
#include <cstdio>
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Vector.hpp"
#include "Mesh.hpp"
#include <memory>
#include "Shader.hpp"

class Object
{
    public:
        glm::vec3 position;
        vector3 rotation;
        vector3 scale;

        std::shared_ptr<Mesh> mesh;
        std::shared_ptr<Shader> shader;

        Object() : position(0), rotation(0), scale(1), shader(nullptr) {};
        Object(std::shared_ptr<Mesh>(pMesh), std::shared_ptr<Shader>(pShader)) : mesh(std::move(pMesh)), shader(std::move(pShader)), position(0), rotation(0), scale(1) {};
        Object(std::shared_ptr<Mesh>(pMesh), std::shared_ptr<Shader>(pShader), glm::vec3 pPosition) : mesh(std::move(pMesh)), shader(std::move(pShader)), position(pPosition), rotation(0), scale(1) {};
        Object(std::shared_ptr<Mesh>(pMesh), std::shared_ptr<Shader>(pShader), vector3 pPosition) : mesh(std::move(pMesh)), shader(std::move(pShader)), position(pPosition), rotation(0), scale(1) {};
        Object(std::shared_ptr<Mesh>(pMesh), std::shared_ptr<Shader>(pShader), glm::vec3 pPosition, vector3 pRotation) : mesh(std::move(pMesh)), shader(std::move(pShader)), position(pPosition), rotation(pRotation), scale(1) {};
        Object(std::shared_ptr<Mesh>(pMesh), std::shared_ptr<Shader>(pShader), glm::vec3 pPosition, vector3 pRotation, vector3 pScale) : mesh(std::move(pMesh)), shader(std::move(pShader)), position(pPosition), rotation(pRotation), scale(pScale) {};
        Object(glm::vec3 pPosition, std::shared_ptr<Shader>(pShader)) : position(pPosition), shader(std::move(pShader)), rotation(0), scale(1){};
        Object(vector3 pPosition, std::shared_ptr<Shader>(pShader)) : position(pPosition), shader(std::move(pShader)), rotation(0), scale(1){};
        Object(glm::vec3 pPosition, vector3 pRotation, std::shared_ptr<Shader>(pShader)) : position(pPosition), rotation(pRotation), shader(std::move(pShader)), scale(1){};
        Object(vector3 pPosition, vector3 pRotation, std::shared_ptr<Shader>(pShader)) : position(pPosition), rotation(pRotation), shader(std::move(pShader)), scale(1){};
        Object(glm::vec3 pPosition, vector3 pRotation, vector3 pScale, std::shared_ptr<Shader>(pShader)) : position(pPosition), rotation(pRotation), scale(pScale), shader(std::move(pShader)){};
        Object(vector3 pPosition, vector3 pRotation, vector3 pScale, std::shared_ptr<Shader>(pShader)) : position(pPosition), rotation(pRotation), scale(pScale), shader(std::move(pShader)){};
        
        Object(Object &&other) noexcept : mesh(std::move(other.mesh)), shader(std::move(other.shader)), position(other.position),rotation(other.rotation), scale(other.scale) {}
        Object(const Object&) = delete;
        
        void render(glm::mat4 view,  glm::mat4 projection);

        /*Pure Transformation with no Speed, Great for setting Positions*/
        void changePos(const glm::vec3 movementVector);
        /*Pure Transformation with no Speed, Great for setting Positions*/
        void changePos(const vector3 movementVector);

        /*Pure rotation with N angles yaw, pitch, roll*/
        void changeRotation(const float yawRotation, const float pitchRotation, const float rollRotation);
        /*Pure rotation with N angles yaw, pitch, roll*/
        void changeRotation(const vector3 rotation);

        glm::mat4 getModelMatrix();

        
        
        std::shared_ptr<Shader> getShader() { return shader; }
        void setShader(std::shared_ptr<Shader> pShader) { shader = std::move(pShader); }

        /*todo: add getModelMatrix implementation
        make uniforms cache
        add uniforms functions
        
        */
        private:
        
};