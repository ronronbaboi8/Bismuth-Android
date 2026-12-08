
#define GLAD_API_CALL
#include "gl.hpp"

#if defined(GEODE_WINDOWS)

struct CastableFuncPtr {
    void* ptr;

    template <typename T>
    operator T() {
        return (T)ptr;
    }
};

static bool loaded = false;

inline void* glGetProcAddressRaw(const char* name) {
    return (void*)wglGetProcAddress(name);
}

inline CastableFuncPtr glGetProcAddress(const char* name) {
    return (CastableFuncPtr)glGetProcAddressRaw(name);
}

bool hasLoadedNewerOpenGLFunctions() {
    return loaded;
}

void loadNewerOpenGLFunctions() {
    glMultiDrawElementsIndirect =
        glGetProcAddress("glMultiDrawElementsIndirect");

    glMultiDrawArraysIndirect =
        glGetProcAddress("glMultiDrawArraysIndirect");

    glDispatchCompute =
        glGetProcAddress("glDispatchCompute");

    glSpecializeShader =
        glGetProcAddress("glSpecializeShader");

    glGetProgramResourceIndex =
        glGetProcAddress("glGetProgramResourceIndex");

    glShaderStorageBlockBinding =
        glGetProcAddress("glShaderStorageBlockBinding");

    loaded = true;
}

#else

/*
    Android uses OpenGL ES and does not use WGL.
    The Android renderer still needs its own compatibility work.
*/

bool hasLoadedNewerOpenGLFunctions() {
    return false;
}

void loadNewerOpenGLFunctions() {
    // Android function loading will be implemented
    // as part of the GLES renderer port.
}

#endif
