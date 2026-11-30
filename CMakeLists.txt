cmake_minimum_required(VERSION 3.16)
project(learn_opengl LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- GLAD (vendored OpenGL 3.3 Core loader, learnopengl.com style) ---
add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

# --- GLFW (installed via Homebrew: brew install glfw) ---
# On Apple Silicon Homebrew installs under /opt/homebrew; on Intel under /usr/local.
# CMAKE_PREFIX_PATH helps find_package locate glfw3Config.cmake.
if(APPLE AND EXISTS "/opt/homebrew")
  list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")
endif()

find_package(glfw3 3.3 REQUIRED)

add_executable(learn_opengl
  src/main.cpp
  src/app.cpp
  src/shader.cpp
  src/lessons/hello_window.cpp
  src/lessons/hello_triangle.cpp
  src/lessons/rectangle.cpp
)
target_include_directories(learn_opengl PRIVATE src)
target_link_libraries(learn_opengl PRIVATE glad glfw)

# macOS needs the OpenGL and Cocoa-related frameworks that GLFW depends on.
# Linking the glfw CMake target usually pulls these in; we also link OpenGL
# explicitly so gl* symbols resolve cleanly when using GLAD.
if(APPLE)
  target_link_libraries(learn_opengl PRIVATE "-framework OpenGL")
endif()
