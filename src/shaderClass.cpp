#include "shaderClass.hpp"
#include <iostream>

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

  compileError(vertexShader, "VERTEX");


  //Fragment Shader
  GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShader, 1, &fragSource, NULL);
  glCompileShader(fragmentShader);

  compileError(fragmentShader, "FRAGMENT");


  //Shader Program
  glAttachShader(ID, vertexShader);
  glAttachShader(ID, fragmentShader);

  glLinkProgram(ID);

  compileError(ID, "PROGRAM");

  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);
}

void Shader::Activate(){
  glUseProgram(ID);
}

void Shader::Delete(){
  glDeleteProgram(ID);
}

void Shader::compileError(unsigned int shader, const char* type){
  GLint hasCompiled;
  char log[1024];
  if(type!="PROGRAM"){
    glGetShaderiv(shader, GL_COMPILE_STATUS, &hasCompiled);
    if(hasCompiled==GL_FALSE){
      glGetShaderInfoLog(shader, 1024, NULL, log);
      std::cout << "SHADER_COMPILATION_ERROR for:"<<type<<"\n"<<std::endl;
    }
  }else{
    glGetProgramiv(shader, GL_COMPILE_STATUS, &hasCompiled);
    if(hasCompiled == GL_FALSE){
      glGetProgramInfoLog(shader, 1024, NULL, log);
      std::cout<<"SHADER_LINKING_ERROR for:"<<type<<"\n"<<std::endl;
    }
  }
}
