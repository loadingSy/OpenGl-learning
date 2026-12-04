#pragma once
#include <cstdio>
#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "Vector.hpp"
#include "Mesh.hpp"
#include <memory>
#include "Shader.hpp"
#include "Material.hpp"
#include "Transform.hpp"

class Object
{

    public:
        Transform transform{vector3(0), vector3(0), vector3(1)};

        std::shared_ptr<Mesh> mesh;
        Material material;
        std::shared_ptr<Shader> shader;

        Object(std::shared_ptr<Mesh> pMesh, std::shared_ptr<Shader> pShader) : mesh(pMesh), shader(pShader), material(Material(pShader)) {};
        Object(std::shared_ptr<Mesh> pMesh, std::shared_ptr<Shader> pShader, Material pMaterial) : mesh(pMesh), shader(pShader), material(pMaterial) {}; 
        Object(std::shared_ptr<Mesh> pMesh, std::shared_ptr<Shader> pShader, Material pMaterial, Transform pTransform) : mesh(pMesh), shader(pShader), material(pMaterial), transform(pTransform) {};


        Object(Object &&other) noexcept : mesh(std::move(other.mesh)), shader(std::move(other.shader)), material(other.material), transform(other.transform) {}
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