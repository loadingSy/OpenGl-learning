#pragma once
#include "Object.hpp"
#include <memory>
#include "Renderable.hpp"


class RenderableObject
: public Object, public Renderable {

    public:

        
        RenderableObject(std::shared_ptr<Mesh> pMesh, std::shared_ptr<Shader> pShader) : Renderable(std::move(pMesh), std::move(pShader), Material(pShader)) {};
        RenderableObject(std::shared_ptr<Mesh> pMesh, std::shared_ptr<Shader> pShader, Material pMaterial) : Renderable(std::move(pMesh), std::move(pShader), pMaterial) {}; 
        RenderableObject(std::shared_ptr<Mesh> pMesh, std::shared_ptr<Shader> pShader, Material pMaterial, Transform pTransform) : Renderable(std::move(pMesh), std::move(pShader), pMaterial), Object(pTransform) {};


        RenderableObject(RenderableObject &&other) noexcept : Renderable(std::move(other.mesh), std::move(other.shader), other.material), Object(other.transform) {}
        RenderableObject(const RenderableObject&) = delete;

        void render( glm::mat4 view,  glm::mat4 projection) override;

        private:
        
};