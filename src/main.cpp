// Hello Window — minimal learnopengl.com-style starter.
// Creates a GLFW window, loads OpenGL via GLAD, clears to a solid color,
// and quits when you press Escape.

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

namespace {

constexpr unsigned int kWidth = 800;
constexpr unsigned int kHeight = 600;

void framebufferSizeCallback(GLFWwindow* /*window*/, int width, int height) {
  // Tell OpenGL the size of the rendering viewport (in pixels).
  glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
  }
}

}  // namespace

int main() {
  // 1) Initialize GLFW and request an OpenGL 3.3 Core context.
  if (!glfwInit()) {
    std::cerr << "Failed to initialize GLFW\n";
    return -1;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
  // Required on macOS: Apple only exposes Core Profile as forward-compatible.
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  // 2) Create the window (and its OpenGL context).
  GLFWwindow* window = glfwCreateWindow(
      kWidth, kHeight, "LearnOpenGL — Hello Window", nullptr, nullptr);
  if (window == nullptr) {
    std::cerr << "Failed to create GLFW window\n";
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

  // 3) Load OpenGL function pointers with GLAD (must happen after context is current).
  if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
    std::cerr << "Failed to initialize GLAD\n";
    glfwTerminate();
    return -1;
  }

  // 4) Render loop: poll input, clear, swap, repeat until the window should close.
  while (!glfwWindowShouldClose(window)) {
    processInput(window);

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();
  return 0;
}
