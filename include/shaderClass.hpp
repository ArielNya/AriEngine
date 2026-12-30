#ifndef SHADER_CLASS_H
#define SHADER_CLASS_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <fstream>

std::string loadShaderSource(const char* filepath);

class Shader{
  public:
    GLuint ID;
    Shader(const char* vertexFile, const char* fragFile);

    void Activate();
    void Delete();
  private:
    void compileError(unsigned int shader, const char* type);
};

#endif
