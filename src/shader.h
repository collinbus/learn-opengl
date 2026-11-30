#pragma once

// Compile a vertex shader and a fragment shader, link them, and delete the
// stage objects. Returns the program id, or 0 if compile or link failed.
unsigned int createShaderProgram(const char* vertexSource,
                                 const char* fragmentSource);
