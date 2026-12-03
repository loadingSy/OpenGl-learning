#pragma once
#include "glad/glad.h"
#include "VBO.hpp"


class VAO
{
    public:
        GLuint id;
        VAO();
        ~VAO();
        void bind();
        void unBind();

        void linkAttribute(VBO vbo, GLuint layout, GLint numComponents, GLenum type, GLsizei stride, const void* offset);
        void linkAttribute(GLuint vboId, GLuint layout, GLint numComponents, GLenum type, GLsizei stride, const void* offset);


        VAO &operator=(VAO&& other)
        {
            if(this == &other) return *this;

            if (id != 0)
            {
                glDeleteVertexArrays(1, &id);
                id = 0;
            }

            this->id = other.id;
            other.id = 0;

            return *this;
        }

        VAO(const VAO&) = delete;

        VAO(VAO &&other) noexcept : id(other.id)
        {
            other.id = 0;
        }

        VAO& operator=(const VAO&) = delete;

    private:
};
