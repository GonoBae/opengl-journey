#pragma once

using GLProc = void (*)();
using GLProcLoader = GLProc (*)(const char*);

bool loadOpenGL(GLProcLoader getProcAddress);