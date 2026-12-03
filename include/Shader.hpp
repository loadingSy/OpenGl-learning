#pragma once
#include "glad/glad.h"
#include <string>
#include <map>

class Shader
{
    public:
        GLuint id = 0;
        void assignShader(std::string vertexShaderFile, std::string fragmentShaderFile);

        Shader(std::string vertexShaderFile, std::string fragmentShaderFile);
        Shader();
        ~Shader();
        void use();
        void unUse();
        void destroy();

        GLuint getUniformLocation(const char *name, const bool cache = true);
        template <typename T>
        void setUniform(const char *name, T value, bool useShader = false);


        Shader &operator=(Shader&& other)
        {
            if(this == &other) return *this;

            if(id != 0)
            {
                glDeleteProgram(id);
                id = 0;
            }

            this->id = other.id;
            other.id = 0;

            this->uniformsLookup = other.uniformsLookup;
            other.uniformsLookup.clear();

            return *this;
        }

        Shader(const Shader&) = delete;

        Shader(Shader &&other) noexcept : id(other.id), uniformsLookup(other.uniformsLookup)
        {
            other.id = 0;
            other.uniformsLookup.clear();
        }

        Shader& operator=(const Shader&) = delete;

    private:
        std::map<std::string, GLuint> uniformsLookup;

};