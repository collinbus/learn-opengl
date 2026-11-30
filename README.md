# Learn OpenGL

Collin's notes and code while working through [learnopengl.com](https://learnopengl.com/).

This repo starts with the **Hello Window** exercise from *Getting Started*: a blank window cleared to a solid color, driven by **GLFW** (window + input) and **GLAD** (OpenGL function loader), built with **CMake**.

---

## Quick start (this repo)

Prerequisites on macOS (Apple Silicon or Intel):

```bash
xcode-select --install          # Apple Clang + SDK (once)
brew install cmake glfw
```

Build and run:

```bash
cd ~/Projects/learn-opengl      # or wherever you cloned this
cmake -B build
cmake --build build
./build/learn_opengl            # rectangle, the latest lesson
./build/learn_opengl window     # clear color only
./build/learn_opengl triangle   # one triangle
./build/learn_opengl rectangle
```

Press **Esc** (or close the window) to quit. `window` is an 800×600 window filled with a teal-ish clear color (`0.2, 0.3, 0.3`). `triangle` and `rectangle` draw the orange shape from the Hello Triangle chapter on top of that clear.

Each lesson lives in `src/lessons/`. Window creation, GLAD, and the render loop are in `src/app.cpp`, so a new lesson only implements `setup`, `draw`, and `shutdown`. To add one: create `src/lessons/<name>.cpp`, declare the `Lesson` in `src/lessons.h`, list it in `src/main.cpp`, and add the file to `CMakeLists.txt`.

---

## How to start a new GLFW application from scratch

This section is the reference for spinning up *another* learnopengl-style project. It explains the “why” where C++ or CMake usually trips people who are strong programmers but new to native C++ tooling.

### Mental model (three pieces)

| Piece | Job |
|-------|-----|
| **GLFW** | Creates an OS window and an OpenGL *context*, and gives you keyboard/mouse events. It does **not** draw triangles for you. |
| **GLAD** | OpenGL on modern systems is a set of function pointers you must load at runtime. GLAD generates C code that loads them. You call `gladLoadGLLoader(...)` once after the context exists. |
| **CMake** | Declares how to compile/link your sources. You run CMake once to *configure*, then build. Think of it as a portable project file, not a makefile you edit by hand. |

Order of operations at runtime:

1. `glfwInit` → create window → `glfwMakeContextCurrent`
2. `gladLoadGLLoader` (context must already be current)
3. Loop: input → `glClear*` → `glfwSwapBuffers` → `glfwPollEvents`

### 1. Prerequisites (macOS)

**Command Line Tools** (compiler + headers):

```bash
xcode-select --install
```

You do **not** need the full Xcode app for GLFW tutorials.

**Homebrew** (package manager):

```bash
# If brew is missing: https://brew.sh
brew install cmake glfw
```

| Tool | Why |
|------|-----|
| `cmake` | Configures the build and generates Ninja/Make/Xcode files |
| `glfw` | Window/context library + CMake package (`glfw3Config.cmake`) |

**Homebrew paths (important on Mac):**

- Apple Silicon: `/opt/homebrew`
- Intel: `/usr/local`

CMake’s `find_package(glfw3)` looks for `glfw3Config.cmake`. Homebrew puts that under e.g. `/opt/homebrew/lib/cmake/glfw3/`. If CMake cannot find GLFW, pass the prefix explicitly:

```bash
cmake -B build -DCMAKE_PREFIX_PATH="$(brew --prefix)"
```

**Frameworks:** On macOS, OpenGL lives in a system framework (`-framework OpenGL`). GLFW also needs Cocoa / IOKit / CoreVideo; the modern `glfw` CMake target usually links those for you. You still often add OpenGL explicitly when using GLAD.

> Apple has deprecated the system OpenGL API in favor of Metal, but OpenGL 3.3/4.1 Core still works for learning. LearnOpenGL’s macOS notes apply: request a **3.3 Core** context and set **`GLFW_OPENGL_FORWARD_COMPAT`**.

### 2. Install / obtain GLFW

**Recommended for learning (system package):**

```bash
brew install glfw
```

Your `CMakeLists.txt` then uses:

```cmake
find_package(glfw3 3.3 REQUIRED)
target_link_libraries(your_app PRIVATE glfw)
```

**Alternative:** vendor GLFW with CMake `FetchContent` so the project is self-contained. Fine for shipping samples; for following the book, Homebrew + `find_package` is simpler and matches “install GLFW, then write code.”

### 3. Generate and include GLAD

LearnOpenGL uses the [GLAD web generator](https://glad.dav1d.de/) (or the `glad` Python package). Settings that match the book’s Getting Started chapters:

| Setting | Value |
|---------|-------|
| Language | **C/C++** |
| Specification | **OpenGL** |
| API (gl) | **Version 3.3** |
| Profile | **Core** |
| Loader | generate the loader (default) |

Download the zip and unpack so you have something like:

```text
external/glad/
  include/glad/glad.h
  include/KHR/khrplatform.h
  src/glad.c
```

**CLI equivalent** (what this repo used):

```bash
pip3 install glad --user
# ensure ~/.local or ~/Library/Python/.../bin is on PATH, then:
glad --profile=core --api=gl=3.3 --generator=c --spec=gl \
     --out-path=external/glad --reproducible
```

In CMake, treat GLAD as a tiny static library:

```cmake
add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)
target_link_libraries(your_app PRIVATE glad)
```

**Include order:** always `#include <glad/glad.h>` **before** `#include <GLFW/glfw3.h>`. GLFW will try to include its own OpenGL headers if GLAD has not already defined the OpenGL types.

### 4. CMake layout

A minimal tree:

```text
my-app/
  CMakeLists.txt
  src/main.cpp
  external/glad/...
```

Skeleton `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.16)
project(my_app LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

if(APPLE AND EXISTS "/opt/homebrew")
  list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew")
endif()

find_package(glfw3 3.3 REQUIRED)

add_executable(hello_window src/main.cpp)
target_link_libraries(hello_window PRIVATE glad glfw)

if(APPLE)
  target_link_libraries(hello_window PRIVATE "-framework OpenGL")
endif()
```

**C++ notes for non-C++ folks:**

- `add_executable` lists the `.cpp` files that become your program.
- `target_link_libraries(... PRIVATE glad glfw)` means: when linking `hello_window`, also link the `glad` and `glfw` libraries. `PRIVATE` = dependents of `hello_window` do not automatically get those libs (you only have one app, so this is the usual choice).
- Out-of-source builds (`cmake -B build`) keep generated files out of your source tree. Always prefer that over running CMake in the project root.

### 5. `main.cpp` skeleton

```cpp
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

int main() {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  GLFWwindow* window = glfwCreateWindow(
      SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", nullptr, nullptr);
  if (!window) {
    std::cerr << "Failed to create GLFW window\n";
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cerr << "Failed to initialize GLAD\n";
    return -1;
  }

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

void processInput(GLFWwindow* window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);
}

void framebuffer_size_callback(GLFWwindow* /*window*/, int width, int height) {
  glViewport(0, 0, width, height);
}
```

What each block does:

1. **Window hints** — ask for OpenGL 3.3 Core (and forward-compat on macOS) *before* creating the window.
2. **Create + make current** — no OpenGL calls work until a context is current on this thread.
3. **GLAD** — load `glClear`, `glViewport`, etc.
4. **Loop** — game/render loop: handle Esc, clear the color buffer, swap front/back buffers, process OS events.

### 6. Build and run

```bash
cmake -B build                 # configure (once, or after CMakeLists changes)
cmake --build build            # compile
./build/hello_window           # run (name matches add_executable)
```

Rebuild after editing `main.cpp`:

```bash
cmake --build build
```

Optional: generate `compile_commands.json` for editor IntelliSense:

```bash
cmake -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

---

## macOS caveats (cheat sheet)

| Caveat | What to do |
|--------|------------|
| Apple Silicon Homebrew path | `/opt/homebrew` — set `CMAKE_PREFIX_PATH` or use the `list(APPEND ...)` in this repo’s CMake |
| `GLFW_OPENGL_FORWARD_COMPAT` | Required on macOS for Core Profile |
| OpenGL framework | Link `-framework OpenGL` when using GLAD |
| Retina / framebuffer size | Use the framebuffer size callback (and later, `glfwGetFramebufferSize`) so the viewport matches pixels, not points |
| OpenGL “deprecated” warnings | Harmless for learning; Apple still provides OpenGL 4.1 Core |
| No window / crash on create | Check that you set Core 3.3 hints *before* `glfwCreateWindow`, and that GLFW installed correctly (`brew info glfw`) |

---

## Repo layout

```text
learn-opengl/
  CMakeLists.txt
  README.md
  src/main.cpp                     # picks a lesson by name
  src/app.cpp                      # GLFW window, GLAD, render loop
  src/lesson.h                     # Lesson function pointers
  src/shader.h / src/shader.cpp    # compile + link helper
  src/lessons/hello_window.cpp
  src/lessons/hello_triangle.cpp
  src/lessons/rectangle.cpp
  external/glad/                   # generated OpenGL 3.3 Core loader
```

## Roadmap

Following learnopengl.com Getting Started:

1. Hello Window (`window`)
2. Hello Triangle (`triangle`, `rectangle`) ← **you are here**
3. Shaders
4. Textures
5. Transformations / Coordinate Systems / Camera

---

## References

- [LearnOpenGL — Hello Window](https://learnopengl.com/Getting-started/Hello-Window)
- [LearnOpenGL — Creating a window](https://learnopengl.com/Getting-started/Creating-a-window)
- [GLFW documentation](https://www.glfw.org/docs/latest/)
- [GLAD generator](https://glad.dav1d.de/)
