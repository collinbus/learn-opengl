#include "lesson.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

namespace {

constexpr unsigned int kWidth = 800;
constexpr unsigned int kHeight = 600;

void framebufferSizeCallback(GLFWwindow* /*window*/, int width, int height) {
  glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
  }
}

}  // namespace

int runLesson(const Lesson& lesson) {
  if (!glfwInit()) {
    std::cerr << "Failed to initialize GLFW\n";
    return 1;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  GLFWwindow* window =
      glfwCreateWindow(kWidth, kHeight, lesson.title, nullptr, nullptr);
  if (window == nullptr) {
    std::cerr << "Failed to create GLFW window\n";
    glfwTerminate();
    return 1;
  }
  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

  if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
    std::cerr << "Failed to initialize GLAD\n";
    glfwTerminate();
    return 1;
  }

  if (!lesson.setup()) {
    std::cerr << "Lesson setup failed: " << lesson.name << "\n";
    glfwTerminate();
    return 1;
  }

  while (!glfwWindowShouldClose(window)) {
    processInput(window);
    lesson.draw();
    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  lesson.shutdown();
  glfwTerminate();
  return 0;
}
