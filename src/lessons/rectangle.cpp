// Rectangle: four vertices, two triangles, drawn with an element buffer.
// https://learnopengl.com/Getting-started/Hello-Triangle

#include "lessons.h"

#include "shader.h"

#include <glad/glad.h>

#include <iostream>

namespace {

unsigned int shaderProgram = 0;
unsigned int VAO = 0;
unsigned int VBO = 0;
unsigned int EBO = 0;
unsigned int indicesCount = 0;

bool setup() {
  float vertices[] = {
      -0.5f, -0.5f, 0.0f,  // bottom left
       0.5f, -0.5f, 0.0f,  // bottom right
      -0.5f,  0.5f, 0.0f,  // top left
       0.5f,  0.5f, 0.0f,  // top right
  };
  unsigned int indices[] = {
      0, 1, 2,  // first triangle
      2, 3, 1,  // second triangle
  };
  indicesCount = sizeof(indices) / sizeof(unsigned int);

  const char* vertexShaderSource =
      "#version 330 core\n"
      "layout (location = 0) in vec3 aPos;\n"
      "void main()\n"
      "{\n"
      "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
      "}";

  const char* fragmentShaderSource =
      "#version 330 core\n"
      "out vec4 FragColor;\n"
      "void main()\n"
      "{\n"
      "  FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
      "}";

  shaderProgram = createShaderProgram(vertexShaderSource, fragmentShaderSource);
  if (shaderProgram == 0) {
    std::cerr << "Failed to create shader program\n";
    return false;
  }

  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);
  glGenBuffers(1, &EBO);

  glBindVertexArray(VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float),
                        reinterpret_cast<void*>(0));
  glEnableVertexAttribArray(0);

  return true;
}

void draw() {
  glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);
  glUseProgram(shaderProgram);
  glBindVertexArray(VAO);
  glDrawElements(GL_TRIANGLES, indicesCount, GL_UNSIGNED_INT, nullptr);
}

void shutdown() {
  glDeleteBuffers(1, &VBO);
  glDeleteBuffers(1, &EBO);
  glDeleteVertexArrays(1, &VAO);
  glDeleteProgram(shaderProgram);
}

}  // namespace

const Lesson kRectangle = {
    "rectangle",
    "LearnOpenGL — Rectangle",
    setup,
    draw,
    shutdown,
};
