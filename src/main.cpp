// Picks a lesson and hands it to the shared window loop in app.cpp.
//
//   ./build/learn_opengl              # rectangle (the latest lesson)
//   ./build/learn_opengl window
//   ./build/learn_opengl triangle
//   ./build/learn_opengl rectangle

#include "lesson.h"
#include "lessons.h"

#include <iostream>
#include <cstring>

namespace {

const Lesson* kLessons[] = {
    &kHelloWindow,
    &kHelloTriangle,
    &kRectangle,
};

const Lesson* findLesson(const char* name) {
  for (const Lesson* lesson : kLessons) {
    if (std::strcmp(lesson->name, name) == 0) {
      return lesson;
    }
  }
  return nullptr;
}

void printUsage() {
  std::cerr << "Usage: learn_opengl [lesson]\n";
  std::cerr << "Lessons:\n";
  for (const Lesson* lesson : kLessons) {
    std::cerr << "  " << lesson->name << "\n";
  }
}

}  // namespace

int main(int argc, char** argv) {
  const char* name = (argc > 1) ? argv[1] : "rectangle";
  const Lesson* lesson = findLesson(name);
  if (lesson == nullptr) {
    std::cerr << "Unknown lesson: " << name << "\n";
    printUsage();
    return 1;
  }
  return runLesson(*lesson);
}
