// Hello Window: a cleared framebuffer and nothing else.
// https://learnopengl.com/Getting-started/Hello-Window

#include "lessons.h"

#include <glad/glad.h>

namespace {

bool setup() { return true; }

void draw() {
  glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);
}

void shutdown() {}

}  // namespace

const Lesson kHelloWindow = {
    "window",
    "LearnOpenGL — Hello Window",
    setup,
    draw,
    shutdown,
};
