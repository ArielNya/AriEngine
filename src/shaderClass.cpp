#include "shaderClass.hpp"

std::string getShaderFile(const char* path){
  std::ifstream in (path, std::ios::binary);
  if(in){
    std::string contents;
    in.seekg(0, std::ios::end);
    contents.resize(in.tellg());
    in.seekg(0, std::ios::beg);
    in.read(&contents[0], contents.size());
    in.close();
    return(contents);
  }
  throw(errno);

}

Shader::Shader(const char* vertexFile, const char* fragFile){
  ID = glCreateProgram();

  std::string vertexCode = getShaderFile(vertexFile);
  std::string fragCode = getShaderFile(fragFile);

  const char* vertexSource = vertexCode.c_str();
  const char* fragSource = fragCode.c_str();

  //Vertex Shader
  GLuint vertexShader  = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertexShader, 1, &vertexSource, NULL);
  glCompileShader(vertexShader);


  //Fragment Shader
  GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShader, 1, &fragSource, NULL);
  glCompileShader(fragmentShader);


  //Shader Program
  glAttachShader(ID, vertexShader);
  glAttachShader(ID, fragmentShader);

  glLinkProgram(ID);
  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);
}

void Shader::Activate(){
  glUseProgram(ID);
}

void Shader::Delete(){
  glDeleteProgram(ID);
}
