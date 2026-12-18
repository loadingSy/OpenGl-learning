#pragma once
#include <memory>
#include "Mesh.hpp"
#include "Material.hpp"

class Renderable
{
    public:
    std::shared_ptr<Mesh> mesh;
    Material material;
    std::shared_ptr<Shader> shader;

    Renderable(std::shared_ptr<Mesh> pMesh, std::shared_ptr<Shader> pShader, Material pMat) : mesh(std::move(pMesh)), shader(std::move(pShader)), material(pMat){};

    std::shared_ptr<Shader> getShader() { return shader; }
    void setShader(std::shared_ptr<Shader> pShader) { shader = std::move(pShader); }

    virtual void render(glm::mat4 view,  glm::mat4 projection);

};  