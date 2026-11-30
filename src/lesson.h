#pragma once

// One learnopengl.com exercise.
// setup() runs once, after the window and OpenGL context exist.
// draw() runs every frame. shutdown() runs once before the window closes.
struct Lesson {
  const char* name;
  const char* title;
  bool (*setup)();
  void (*draw)();
  void (*shutdown)();
};

// Creates the GLFW window, loads GLAD, then runs the lesson.
// Returns 0 on a normal quit, non-zero if the window or setup failed.
int runLesson(const Lesson& lesson);
