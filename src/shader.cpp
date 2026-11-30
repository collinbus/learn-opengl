#include "shader.h"

#include <glad/glad.h>

#include <iostream>

namespace {

unsigned int compileShader(unsigned int type, const char* source) {
  unsigned int shader = glCreateShader(type);
  glShaderSource(shader, 1, &source, nullptr);
  glCompileShader(shader);

  int success = 0;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetShaderInfoLog(shader, 512, nullptr, infoLog);
    const char* label = (type == GL_VERTEX_SHADER) ? "VERTEX" : "FRAGMENT";
    std::cerr << "ERROR::SHADER::" << label << "::COMPILATION_FAILED\n"
              << infoLog << std::endl;
    glDeleteShader(shader);
    return 0;
  }
  return shader;
}

}  // namespace

unsigned int createShaderProgram(const char* vertexSource,
                                 const char* fragmentSource) {
  unsigned int vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
  unsigned int fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
  if (vertexShader == 0 || fragmentShader == 0) {
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    return 0;
  }

  unsigned int program = glCreateProgram();
  glAttachShader(program, vertexShader);
  glAttachShader(program, fragmentShader);
  glLinkProgram(program);

  int success = 0;
  glGetProgramiv(program, GL_LINK_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetProgramInfoLog(program, 512, nullptr, infoLog);
    std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n"
              << infoLog << std::endl;
    glDeleteProgram(program);
    program = 0;
  }

  // Safe after link: the program owns the executable.
  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);
  return program;
}
