// Hello Triangle — learnopengl.com-style starter.
// GLFW window + GLAD, then a single orange triangle via a small shader helper.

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

// Compile one shader stage (vertex or fragment). Returns 0 on failure.
unsigned int compileShader(GLenum type, const char* source) {
  unsigned int shader = glCreateShader(type);
  glShaderSource(shader, 1, &source, nullptr);
  glCompileShader(shader);

  int success = 0;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    char infoLog[512];
    glGetShaderInfoLog(shader, 512, nullptr, infoLog);
    const char* label =
        (type == GL_VERTEX_SHADER) ? "VERTEX" : "FRAGMENT";
    std::cerr << "ERROR::SHADER::" << label << "::COMPILATION_FAILED\n"
              << infoLog << std::endl;
    glDeleteShader(shader);
    return 0;
  }
  return shader;
}

// Build a program from vertex + fragment source. Deletes the stage shaders
// after a successful link (the program keeps the linked executable).
unsigned int createShaderProgram(const char* vertexSource,
                                 const char* fragmentSource) {
  unsigned int vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
  unsigned int fragmentShader =
      compileShader(GL_FRAGMENT_SHADER, fragmentSource);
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

  // Safe after link: program owns the executable; these are just stage objects.
  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);
  return program;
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
      kWidth, kHeight, "LearnOpenGL — Hello Triangle", nullptr, nullptr);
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

  float vertices[] = {
      -0.5f, -0.5f, 0.0f, // bottom left
       0.5f, -0.5f, 0.0f, // bottom right
      -0.5f,  0.5f, 0.0f, // top left
       0.5f,  0.5f, 0.0f, // top right
  };
  unsigned int indices[] = {
    0, 1, 2,
    2, 3, 1
  };
  unsigned int indicesCount = sizeof(indices) / sizeof(unsigned int);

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

  unsigned int shaderProgram =
      createShaderProgram(vertexShaderSource, fragmentShaderSource);
  if (shaderProgram == 0) {
    std::cerr << "Failed to create shader program\n";
    glfwTerminate();
    return -1;
  }

  unsigned int VAO = 0;
  unsigned int VBO = 0;
  unsigned int EBO = 0;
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

  // 4) Render loop: poll input, clear, draw, swap, repeat.
  while (!glfwWindowShouldClose(window)) {
    processInput(window);

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, indicesCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glDeleteBuffers(1, &VBO);
  glDeleteVertexArrays(1, &VAO);
  glDeleteProgram(shaderProgram);
  glfwTerminate();
  return 0;
}
