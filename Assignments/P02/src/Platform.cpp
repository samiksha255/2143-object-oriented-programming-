// Platform.cpp - opens a file with the operating system's default program.

#include "Platform.h"

#include <cstdlib>   // std::system
#include <string>

// Only one of these three branches is kept by the preprocessor, depending
// on which operating system the program is compiled on.
bool openInDefaultViewer(const std::string& path) {
#if defined(_WIN32)
    std::string cmd = "start \"\" \"" + path + "\"";
#elif defined(__APPLE__)
    std::string cmd = "open \"" + path + "\"";
#else
    std::string cmd = "xdg-open \"" + path + "\" >/dev/null 2>&1";
#endif
    return std::system(cmd.c_str()) == 0;
}
