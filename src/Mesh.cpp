#include "glad/glad.h"
#include "Mesh.hpp"

Mesh::Mesh(const GLfloat* vertices, GLsizeiptr verticesSize, const GLuint *Indices, GLsizeiptr size)
: vaoId(0), vboId(0), eboId(0), vSize(0), iSize(0)
{
    assignIndices(Indices, size);
    assignVertices(vertices, verticesSize);
    vaoId = vao.id;
}
Mesh::Mesh(VAO &&pVao, VBO &&pVbo, EBO &&pEbo) : vSize(0), iSize(0), vao(std::move(pVao)), vbo(std::move(pVbo)), ebo(std::move(pEbo))
{
    iSize = ebo.getIsize();
    vSize = vbo.getVsize();
    vaoId = vao.id;
    vboId = vbo.id;
    eboId = ebo.id;

    vao.bind();
    ebo.bind();
    vao.unBind();
}

Mesh::Mesh()
: vaoId(0), vboId(0), eboId(0), vSize(0), iSize(0)
{
    vaoId = vao.id;
}
VAO *Mesh::getVAO()
{
    return &vao;
}
VBO *Mesh::getVBO()
{
    return &vbo; 
}
EBO *Mesh::getEBO()
{
    return &ebo;
}

void Mesh::assignIndices(const GLuint *Indices, GLsizeiptr size)
{
    iSize = size;
    vao.bind();
    ebo.setData(Indices, size);
    ebo.bind();
    vao.unBind();
    ebo.unBind();

    eboId = ebo.id;
}
void Mesh::assignVertices(const GLfloat* vertices, GLsizeiptr size)
{
    vSize = size;
    vao.bind();
    vbo.setData(vertices, size);
    vbo.bind();
    vao.unBind();
    vbo.unBind();
    vboId = vbo.id;
}

GLsizeiptr Mesh::getVsize()
{
    return vSize;
}
GLsizeiptr Mesh::getIsize()
{
    return iSize;
}