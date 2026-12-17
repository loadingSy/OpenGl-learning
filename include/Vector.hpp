#pragma once
#include <string>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class vector3
{
    public:
    float x;
    float y;
    float z;

    std::string str() const;
    vector3 radians();
    vector3(float vx, float vy, float vz);
    vector3(float v);
    vector3(const glm::vec3& vec);


    static const vector3 Up;
    static const vector3 Right;
    static const vector3 Forward;


    vector3 operator+(const vector3 &v) const
    {
        return vector3(v.x + x, v.y + y, v.z + z);
    };
    vector3 operator+(const glm::vec3 &v) const
    {
        return vector3(v.x + x, v.y + y, v.z + z);
    };
    vector3 operator-(const vector3 &v) const
    {
        return vector3(x - v.x, y - v.y, z - v.z);
    };
    vector3 operator-(const glm::vec3 &v) const
    {
        return vector3(x - v.x, y - v.y, z - v.z);
    };
    vector3 operator*(const vector3 &v) const
    {
        return vector3(v.x * x, v.y * y, v.z * z);
    };
    vector3 operator*(float v) const {
        return vector3(v * x, v * y, v * z);
    };
    vector3 operator*(double v) const {
        return vector3(v * x, v * y, v * z);
    };
    vector3 operator*(int v) const {
        return vector3(v * x, v * y, v * z);
    };
    vector3 operator*(const glm::vec3 &v) const
    {
        return vector3(v.x * x, v.y * y, v.z * z);
    };
    vector3& operator*=(float v)
    {
        x *= v;
        y *= v;
        z *= v;
        return *this;
    }
    vector3& operator*=(double v)
    {
        x *= static_cast<float>(v);
        y *= static_cast<float>(v);
        z *= static_cast<float>(v);
        return *this;
    }
    vector3& operator*=(const vector3 &v)
    {
        x *= v.x;
        y *= v.y;
        z *= v.z;
        return *this;
    }
    vector3& operator*=(const glm::vec3 &v)
    {
        x *= v.x;
        y *= v.y;
        z *= v.z;
        return *this;
    }

    vector3 operator/(const vector3 &v) const
    {
        return vector3(v.x / x, v.y / y, v.z / z);
    };
    vector3 operator/(float v) const {
        return vector3(v / x, v / y, v / z);
    };
    vector3 operator/(double v) const {
        return vector3(v / x, v / y, v / z);
    };
    vector3 operator/(int v) const {
        return vector3(v / x, v / y, v / z);
    };
    vector3 operator/(const glm::vec3 &v) const
    {
        return vector3(v.x / x, v.y / y, v.z / z);
    };
    vector3& operator/=(float v)
    {
        x /= v;
        y /= v;
        z /= v;
        return *this;
    }
    vector3& operator/=(double v)
    {
        x /= static_cast<float>(v);
        y /= static_cast<float>(v);
        z /= static_cast<float>(v);
        return *this;
    }
    vector3& operator/=(const vector3 &v)
    {
        x /= v.x;
        y /= v.y;
        z /= v.z;
        return *this;
    }
    vector3& operator/=(const glm::vec3 &v)
    {
        x /= v.x;
        y /= v.y;
        z /= v.z;
        return *this;
    }

    vector3& operator+=(const glm::vec3 &v)
    {
        this->x += v.x;
        this->y += v.y;
        this->z += v.z;
        return *this;
    }
    vector3& operator+=(const vector3 &v)
    {
        this->x += v.x;
        this->y += v.y;
        this->z += v.z;
        return *this;
    }
    
    operator glm::vec3() const {
        return glm::vec3(x,y,z);
    }
    bool isUniform() const {return x == y && y == z;}

};

inline const vector3 vector3::Up = vector3(0,1,0);
inline const vector3 vector3::Forward = vector3(0,0,-1);
inline const vector3 vector3::Right = vector3(1,0,0);

inline vector3 operator*(float scalar, const vector3& v) { return v * scalar; }
inline vector3 operator*(double scalar, const vector3& v) { return v * scalar; }
inline vector3 operator*(int scalar, const vector3& v) { return v * scalar; }

inline vector3 operator/(float scalar, const vector3& v) { return v / scalar; }
inline vector3 operator/(double scalar, const vector3& v) { return v / scalar; }
inline vector3 operator/(int scalar, const vector3& v) { return v / scalar; }


class vector2
{
    public:
    float x;
    float y;

    std::string str() const;
    vector2(float vx, float vy);
    vector2(float v);
    vector2(const glm::vec2& vec);

    vector2 operator+(const vector2 &v)
    {
        return vector2(v.x + x, v.y + y);
    };
    vector2 operator+(const glm::vec2 &v)
    {
        return vector2(v.x + x, v.y + y);
    };
    vector2 operator*(const vector2 &v)
    {
        return vector2(v.x * x, v.y * y);
    };
    vector2 operator*(const glm::vec2 &v)
    {
        return vector2(v.x * x, v.y * y);
    };
    vector2& operator+=(const glm::vec2 &v)
    {
        this->x += v.x;
        this->y += v.y;
        return *this;
    }
    vector2& operator+=(const vector2 &v)
    {
        this->x += v.x;
        this->y += v.y;
        return *this;
    }
    
    operator glm::vec2()const {
        return glm::vec2(x,y);
    }
    
};


