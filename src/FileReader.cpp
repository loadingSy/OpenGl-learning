#include "../include/FileReader.hpp"
#include <cctype>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <minwindef.h>
#include <sstream>
#include <string>
#include <vector>


enum DATATYPE
{
    TYPE_INT = 0,
    TYPE_UINT = 1,
    TYPE_FLOAT = 2,
};

bool isCharAtStart(const char &c, const std::string& buffer);
bool isCharAtEnd(const char &c, const std::string& buffer);
bool isCharHasDuplicate(const char &c, const std::string& buffer);
bool isCharNearOther(const char &c, const char &oC, const std::string& buffer);
bool isCharADigit(const char &c);
bool isBufferEmpty(const std::string &buffer);
bool isCharInBuffer(const char &c, const std::string &buffer);
bool isBufferHasDigit(const std::string& buffer);

bool isBufferValid(DATATYPE type, const std::string& buffer);
bool isFloatBufferHasInvalidChar(const std::string& buffer);
bool isIntBufferHasInvalidChar(const std::string& buffer);
bool isUintBufferHasInvalidChar(const std::string& buffer);



std::string readFullFile(std::string filePath)
{
    std::fstream file(filePath);
    if(!file.is_open())
    {
        std::cerr << "\nFile Failed To Open:" << filePath;
        return "";
    }

    std::stringstream ss;
    ss << file.rdbuf();
    
    file.close();

    return ss.str();
};

template <>
std::vector<float> readFileToVector(const std::string &filePath, char delimiter)
{   
    std::fstream file(filePath, std::ios::in);
    if(!file.is_open())
    {
        std::cout << "\nError: couldnt read file(int) \"" << filePath << "\"\n";
        return std::vector<float>();
    }

    std::vector<float> dataVec;
    std::string buffer;

    char c = ' ';
    while (file.get(c)) 
    {
        if (c == delimiter)
        {
            if(!buffer.empty())
            {
                bool accept = isBufferValid(DATATYPE::TYPE_FLOAT, buffer);

                if(accept)
                    dataVec.push_back(std::stof(buffer));
                else
                    std::cout << "\nFailed to read float in buffer \"" << buffer << "\" in \"" << filePath << "\"\n";
                
                buffer.clear();
            }
            else 
            {
                std::cout << "\nFound empty elemnt in \"" << filePath << "\"\n";
                buffer.clear();
            }
        }
        else 
        {
            if(c != ' ' && c != '\n' && c != '\r' && c != '\t')
            buffer += c;
        }
    }
    if(!buffer.empty())
    {
        bool accept = isBufferValid(DATATYPE::TYPE_FLOAT, buffer);

        if(accept)
            dataVec.push_back(std::stof(buffer));
        else
            std::cout << "\nFailed to read float in buffer \"" << buffer << "\" in \"" << filePath << "\"\n";
        
        buffer.clear();
    }

    if(file.eof())
        std::cout << "\nRead complete Successfully, \"" << filePath << "\"\n";

    return dataVec;
}





std::vector<int> readFileToVector(const std::string &filePath, char delimiter)
{
    std::fstream file(filePath, std::ios::in);
    if(!file.is_open())
    {
        std::cout << "\nError: couldnt read file(int) \"" << filePath << "\"\n";
        return std::vector<int>();
    }

    std::vector<int> dataVec;
    std::string buffer;

    char c = ' ';
    while (file.get(c)) 
    {
        if (c == delimiter)
        {
            if(!buffer.empty())
            {
                bool accept = isBufferValid(DATATYPE::TYPE_INT, buffer);

                if(accept)
                    dataVec.push_back(std::stof(buffer));
                else
                    std::cout << "\nFailed to read int in buffer \"" << buffer << "\" in \"" << filePath << "\"\n";
                
                buffer.clear();
            }
            else 
            {
                std::cout << "\nFound empty elemnt in \"" << filePath << "\"\n";
                buffer.clear();
            }
        }
        else 
        {
            if(c != ' ' && c != '\n' && c != '\r' && c != '\t')
                buffer += c;
        }
    }
    if(!buffer.empty())
    {
        bool accept = isBufferValid(DATATYPE::TYPE_UINT, buffer);

        if(accept)
            dataVec.push_back(std::stof(buffer));
        else
            std::cout << "\nFailed to read int in buffer \"" << buffer << "\" in \"" << filePath << "\"\n";
        
        buffer.clear();
    }

    if(file.eof())
        std::cout << "\nRead complete Successfully, \"" << filePath << "\"\n";

    return dataVec;
}

template <>
std::vector<unsigned int> readFileToVector(const std::string &filePath, char delimiter)
{
    std::fstream file(filePath, std::ios::in);
    if(!file.is_open())
    {
        std::cout << "\nError: couldnt read file(uint) \"" << filePath << "\"\n";
        return std::vector<unsigned int>();
    }

    std::vector<unsigned int> dataVec;
    std::string buffer;

    char c = ' ';
    while (file.get(c)) 
    {
        if (c == delimiter)
        {
            if(!buffer.empty())
            {
                bool accept = isBufferValid(DATATYPE::TYPE_UINT, buffer);

                if(accept)
                    dataVec.push_back(std::stof(buffer));
                else
                    std::cout << "\nFailed to read uint in buffer \"" << buffer << "\" in \"" << filePath << "\"\n";
                
                buffer.clear();
            }
            else 
            {
                std::cout << "\nFound empty elemnt in \"" << filePath << "\"\n";
                buffer.clear();
            }
        }
        else 
        {
            if(c != ' ' && c != '\n' && c != '\r' && c != '\t')
                buffer += c;
        }
    }
    if(!buffer.empty())
    {
        bool accept = isBufferValid(DATATYPE::TYPE_UINT, buffer);

        if(accept)
            dataVec.push_back(std::stof(buffer));
        else
            std::cout << "\nFailed to read uint in buffer \"" << buffer << "\" in \"" << filePath << "\"\n";
        
        buffer.clear();
    }

    if(file.eof())
        std::cout << "\nRead complete Successfully, \"" << filePath << "\"\n";

    return dataVec;
}


bool isCharAtStart(const char &c, const std::string& buffer)
{
    return (buffer[0] == c);
}
bool isCharAtEnd(const char &c, const std::string& buffer)
{
    return (buffer[buffer.size()-1] == c);
}
bool isCharHasDuplicate(const char &c, const std::string& buffer)
{
    int count = 0;
    for(char bufferC : buffer) 
        if (bufferC == c)
            count++;
    return count > 1;
}
bool isCharNearOther(const char &c, const char &oC, const std::string& buffer)
{
    int cPos = buffer.find(c);
    int oCPos = buffer.find(oC);
    return cPos != -1 && oCPos != -1 && (cPos-oCPos == -1 || cPos-oCPos == 1);
}
bool isCharADigit(const char &c)
{
    return std::isdigit(static_cast<unsigned char>(c));
}
bool isBufferEmpty(const std::string &buffer)
{
    return buffer.empty();
}
bool isCharInBuffer(const char &c, const std::string &buffer)
{
    return buffer.find(c) != std::string::npos /*|| buffer.find(std::tolower(c))*/;
}
bool isBufferHasDigit(const std::string& buffer)
{
    for (char c : buffer) {
        if (std::isdigit(static_cast<unsigned char>(c))) return true;
    }
    return false;
}

bool isBufferValid(DATATYPE type, const std::string& buffer)
{
    bool accept = true;
    switch(type)
    {
        case TYPE_FLOAT:
            //if there is an f and there is one of these (the f isnt at the end) or (f is duplicated) or (the f is near a minus) or (the f is near a plus) 
            if(isCharInBuffer('f', buffer) && (!isCharAtEnd('f', buffer) || isCharHasDuplicate('f', buffer) || isCharNearOther('f', '-', buffer) || isCharNearOther('f', '+', buffer))) accept = false;
            //if there is a dot and there is one of these (the dot is at the end) or (the dot is near the f) or (there is another dot)
            if(isCharInBuffer('.', buffer) && (isCharAtEnd('.', buffer) || isCharNearOther('.', 'f', buffer) || isCharHasDuplicate('.', buffer))) accept = false;
            //if there is a minus and there is one of these (the minus isnt at the start) or (there is another minus) or (there is a plus)
            if(isCharInBuffer('-', buffer) && (!isCharAtStart('-', buffer) || isCharHasDuplicate('-', buffer) || isCharInBuffer('+', buffer))) accept = false;
            //if there is a plus and there is one of these (the plus isnt at the start) or (there is another plus) or (there is a minus)
            if(isCharInBuffer('+', buffer) && (!isCharAtStart('+', buffer) || isCharHasDuplicate('+', buffer) || isCharInBuffer('-', buffer))) accept = false;
            //if there is no digit
            if(!isBufferHasDigit(buffer)) accept = false;
            //if there is invalid character
            if(isFloatBufferHasInvalidChar(buffer)) accept = false;
            return accept;
            break;
        case TYPE_UINT:
            if(isUintBufferHasInvalidChar(buffer)) accept = false;
            return accept;    
            break;
        case TYPE_INT:
            if(isIntBufferHasInvalidChar(buffer)) accept = false;
            if(isCharInBuffer('+', buffer) && (!isCharAtStart('+', buffer) || isCharHasDuplicate('+', buffer) || isCharInBuffer('-', buffer))) accept = false;
            if(isCharInBuffer('-', buffer) && (!isCharAtStart('-', buffer) || isCharHasDuplicate('-', buffer) || isCharInBuffer('+', buffer))) accept = false;
            return accept;
            break;
        default:
        break;
    }
    

    return false;
}

bool isFloatBufferHasInvalidChar(const std::string& buffer)
{
    for (char c : buffer) {
        // Allow digits, '.', '+', '-', 'f' (add "|| c == 'F'" if you want uppercase F allowed)
        if (!std::isdigit(static_cast<unsigned char>(c)) && 
            c != '.' && c != '+' && c != '-' && c != 'f' && c != 'F') {
            return true;
        }
    }
    return false;
}
bool isIntBufferHasInvalidChar(const std::string& buffer)
{
    for (char c : buffer) { 
        if (!std::isdigit(static_cast<unsigned char>(c)) && 
            c != '+' && c != '-') {
            return true;
        }
    }
    return false;
}
bool isUintBufferHasInvalidChar(const std::string& buffer)
{
    for (char c : buffer) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return true;
        }
    }
    return false;
}