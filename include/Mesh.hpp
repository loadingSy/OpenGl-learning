#pragma once
#include "glad/glad.h"
#include "VBO.hpp"
#include "EBO.hpp"
#include "VAO.hpp"
#include <utility>
#include "GlHelpers.hpp"

class Mesh
{
    public:
        GLuint vboId;
        GLuint vaoId;
        GLuint eboId;

        std::vector<AttribSpec> attribsList = 
        {
            {0, 3, true},
            {1, 3, true},
            {2, 2, true},
            {3, 3, true}
        };

        void assignVertices(const GLfloat* vertices, GLsizeiptr size);
        void assignIndices(const GLuint *Indices, GLsizeiptr size);

        Mesh(const GLfloat* vertices, GLsizeiptr verticesSize, const GLuint *Indices, GLsizeiptr size);
        Mesh(VAO &&pVao, VBO &&pVbo, EBO &&pEbo);
        Mesh();
        

        Mesh(Mesh&& other) noexcept : vaoId(other.vaoId), vboId(other.vboId), eboId(other.eboId), vao(std::move(other.vao)), vbo(std::move(other.vbo)), ebo(std::move(other.ebo)), vSize(other.vSize), iSize(other.iSize)
        {

            other.vaoId = 0;
            other.vao.id = 0;
            
            other.vboId = 0;
            other.vbo.id = 0;

            other.eboId = 0;
            other.ebo.id = 0;

            other.vSize = 0;
            other.iSize = 0;
        }

        //this is the destination (the left side)
        //v is the source
        Mesh& operator=(Mesh &&v)
        {
            if (this == &v) return *this;

            this->eboId = v.eboId;
            this->vboId = v.vboId;
            this->vaoId = v.vaoId;

            this->vSize = v.vSize;
            this->iSize = v.iSize;

            v.ebo.id = 0;
            v.eboId = 0;

            v.vao.id = 0;
            v.vaoId = 0;

            v.vbo.id = 0;
            v.vboId = 0;

            v.vSize = 0;
            v.iSize = 0;
            
            return *this;
        }

        
        Mesh(const Mesh&) = delete;
        Mesh& operator=(const Mesh&) = delete;
        

    GLsizeiptr getVsize();
    GLsizeiptr getIsize();
    VAO *getVAO();
    VBO *getVBO();
    EBO *getEBO();

    private:
        GLsizeiptr vSize;
        GLsizeiptr iSize;
        VAO vao;
        VBO vbo;
        EBO ebo;

        void genVao();
};