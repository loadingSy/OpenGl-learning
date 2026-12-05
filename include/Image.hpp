#pragma once
#include "stb_include.h"
#include "glad/glad.h"
#include <GL/gl.h>
#include <string>

// GLint img1W, img1H, img1ClrChnls;
//     std::string img1Path = getProjectPath("assets/textures/toms.jpg");
//     unsigned char *img1 = stbi_load(getProjectPath("assets/textures/toms.jpg").c_str(), &img1W, &img1H, &img1ClrChnls, 0);
    
//     if(img1 == NULL)
//     {
//         std::cerr << "Image failed to load";
//     }

class Image
{
    public:
        GLuint id;
        GLint slotId;
        unsigned char *imgBuffer;
        Image(std::string imgPath, int setColorChannels, GLint filter = GL_LINEAR);
        ~Image();

        void generateImage(int setColorChannels, GLint imgFilter);
        void generateImage(std::string imgPath, int setColorChannels, GLint imgFilter);
        void bind(GLenum slot);
        void unBind();

        Image(Image &&other) noexcept : id(other.id), slotId(other.slotId), imgBuffer(other.imgBuffer), imgPath(other.imgPath), width(other.width), height(other.height), colorChannels(other.colorChannels)
        {
            other.slotId = 0;
            other.id = 0;
            other.imgBuffer = nullptr;
            other.imgPath = "";
            other.height = 0;
            other.width = 0;
            other.colorChannels = 0;
        }

        Image& operator=(Image &&v)
        {
            if (this == &v) return *this;

            this->colorChannels = v.colorChannels;
            this->height = v.height;
            this->id = v.id;
            this->slotId = v.slotId;
            this->imgBuffer = v.imgBuffer;
            this->imgPath = v.imgPath;
            this->width = v.width;
            
            v.id = 0;
            v.slotId = 0;
            v.imgBuffer = nullptr;
            v.imgPath = "";
            v.height = 0;
            v.width = 0;
            v.colorChannels = 0;

            
            return *this;
        }

        std::string imgPath;
        GLint width, height, colorChannels;
    private:
};