#include <glad/gl.h>

#include <cstdio>

// Definitions of the pointers declared in glad/gl.h.
PFNGLCREATESHADERPROC glCreateShader = nullptr;
PFNGLSHADERSOURCEPROC glShaderSource = nullptr;
PFNGLCOMPILESHADERPROC glCompileShader = nullptr;
PFNGLGETSHADERIVPROC glGetShaderiv = nullptr;
PFNGLGETSHADERINFOLOGPROC glGetShaderInfoLog = nullptr;
PFNGLCREATEPROGRAMPROC glCreateProgram = nullptr;
PFNGLATTACHSHADERPROC glAttachShader = nullptr;
PFNGLLINKPROGRAMPROC glLinkProgram = nullptr;
PFNGLGETPROGRAMIVPROC glGetProgramiv = nullptr;
PFNGLGETPROGRAMINFOLOGPROC glGetProgramInfoLog = nullptr;
PFNGLDETACHSHADERPROC glDetachShader = nullptr;
PFNGLDELETESHADERPROC glDeleteShader = nullptr;
PFNGLDELETEPROGRAMPROC glDeleteProgram = nullptr;
PFNGLUSEPROGRAMPROC glUseProgram = nullptr;
PFNGLGETUNIFORMLOCATIONPROC glGetUniformLocation = nullptr;
PFNGLUNIFORM1IPROC glUniform1i = nullptr;
PFNGLUNIFORM1FPROC glUniform1f = nullptr;
PFNGLUNIFORM2FPROC glUniform2f = nullptr;
PFNGLUNIFORM3FPROC glUniform3f = nullptr;
PFNGLUNIFORM4FPROC glUniform4f = nullptr;
PFNGLDISPATCHCOMPUTEPROC glDispatchCompute = nullptr;
PFNGLMEMORYBARRIERPROC glMemoryBarrier = nullptr;
PFNGLCREATETEXTURESPROC glCreateTextures = nullptr;
PFNGLTEXTURESTORAGE2DPROC glTextureStorage2D = nullptr;
PFNGLTEXTUREPARAMETERIPROC glTextureParameteri = nullptr;
PFNGLCLEARTEXIMAGEPROC glClearTexImage = nullptr;
PFNGLBINDTEXTUREUNITPROC glBindTextureUnit = nullptr;
PFNGLBINDIMAGETEXTUREPROC glBindImageTexture = nullptr;
PFNGLCREATEFRAMEBUFFERSPROC glCreateFramebuffers = nullptr;
PFNGLDELETEFRAMEBUFFERSPROC glDeleteFramebuffers = nullptr;
PFNGLNAMEDFRAMEBUFFERTEXTUREPROC glNamedFramebufferTexture = nullptr;
PFNGLNAMEDFRAMEBUFFERDRAWBUFFERSPROC glNamedFramebufferDrawBuffers = nullptr;
PFNGLBINDFRAMEBUFFERPROC glBindFramebuffer = nullptr;
PFNGLCREATEVERTEXARRAYSPROC glCreateVertexArrays = nullptr;
PFNGLDELETEVERTEXARRAYSPROC glDeleteVertexArrays = nullptr;
PFNGLBINDVERTEXARRAYPROC glBindVertexArray = nullptr;
PFNGLUNIFORMMATRIX4FVPROC glUniformMatrix4fv = nullptr;
PFNGLCREATEBUFFERSPROC glCreateBuffers = nullptr;
PFNGLNAMEDBUFFERSTORAGEPROC glNamedBufferStorage = nullptr;
PFNGLDELETEBUFFERSPROC glDeleteBuffers = nullptr;
PFNGLVERTEXARRAYVERTEXBUFFERPROC glVertexArrayVertexBuffer = nullptr;
PFNGLVERTEXARRAYATTRIBFORMATPROC glVertexArrayAttribFormat = nullptr;
PFNGLVERTEXARRAYATTRIBBINDINGPROC glVertexArrayAttribBinding = nullptr;
PFNGLENABLEVERTEXARRAYATTRIBPROC glEnableVertexArrayAttrib = nullptr;
PFNGLVERTEXARRAYELEMENTBUFFERPROC glVertexArrayElementBuffer = nullptr;
PFNGLCREATERENDERBUFFERSPROC glCreateRenderbuffers = nullptr;
PFNGLNAMEDRENDERBUFFERSTORAGEPROC glNamedRenderbufferStorage = nullptr;
PFNGLNAMEDFRAMEBUFFERRENDERBUFFERPROC glNamedFramebufferRenderbuffer = nullptr;
PFNGLDELETERENDERBUFFERSPROC glDeleteRenderbuffers = nullptr;
PFNGLCOPYIMAGESUBDATAPROC glCopyImageSubData = nullptr;

namespace
{
    // wglGetProcAddress can return a small sentinel value on failure for some
    // drivers, so fall back to the opengl32 module for those names.
    void* getGLProc(const char* name)
    {
        void* p = reinterpret_cast<void*>(wglGetProcAddress(name));
        const bool bad = (p == nullptr) ||
                         (p == reinterpret_cast<void*>(1)) ||
                         (p == reinterpret_cast<void*>(2)) ||
                         (p == reinterpret_cast<void*>(3)) ||
                         (p == reinterpret_cast<void*>(-1));
        if (bad)
        {
            HMODULE module = GetModuleHandleA("opengl32.dll");
            p = reinterpret_cast<void*>(GetProcAddress(module, name));
        }
        return p;
    }
}

bool LoadOpenGLFunctions()
{
    int missing = 0;

#define LOAD(type, name)                                   \
    name = reinterpret_cast<type>(getGLProc(#name));       \
    if (name == nullptr)                                   \
    {                                                      \
        std::fprintf(stderr, "Missing GL function: %s\n", #name); \
        ++missing;                                         \
    }

    LOAD(PFNGLCREATESHADERPROC, glCreateShader);
    LOAD(PFNGLSHADERSOURCEPROC, glShaderSource);
    LOAD(PFNGLCOMPILESHADERPROC, glCompileShader);
    LOAD(PFNGLGETSHADERIVPROC, glGetShaderiv);
    LOAD(PFNGLGETSHADERINFOLOGPROC, glGetShaderInfoLog);
    LOAD(PFNGLCREATEPROGRAMPROC, glCreateProgram);
    LOAD(PFNGLATTACHSHADERPROC, glAttachShader);
    LOAD(PFNGLLINKPROGRAMPROC, glLinkProgram);
    LOAD(PFNGLGETPROGRAMIVPROC, glGetProgramiv);
    LOAD(PFNGLGETPROGRAMINFOLOGPROC, glGetProgramInfoLog);
    LOAD(PFNGLDETACHSHADERPROC, glDetachShader);
    LOAD(PFNGLDELETESHADERPROC, glDeleteShader);
    LOAD(PFNGLDELETEPROGRAMPROC, glDeleteProgram);
    LOAD(PFNGLUSEPROGRAMPROC, glUseProgram);
    LOAD(PFNGLGETUNIFORMLOCATIONPROC, glGetUniformLocation);
    LOAD(PFNGLUNIFORM1IPROC, glUniform1i);
    LOAD(PFNGLUNIFORM1FPROC, glUniform1f);
    LOAD(PFNGLUNIFORM2FPROC, glUniform2f);
    LOAD(PFNGLUNIFORM3FPROC, glUniform3f);
    LOAD(PFNGLUNIFORM4FPROC, glUniform4f);
    LOAD(PFNGLDISPATCHCOMPUTEPROC, glDispatchCompute);
    LOAD(PFNGLMEMORYBARRIERPROC, glMemoryBarrier);
    LOAD(PFNGLCREATETEXTURESPROC, glCreateTextures);
    LOAD(PFNGLTEXTURESTORAGE2DPROC, glTextureStorage2D);
    LOAD(PFNGLTEXTUREPARAMETERIPROC, glTextureParameteri);
    LOAD(PFNGLCLEARTEXIMAGEPROC, glClearTexImage);
    LOAD(PFNGLBINDTEXTUREUNITPROC, glBindTextureUnit);
    LOAD(PFNGLBINDIMAGETEXTUREPROC, glBindImageTexture);
    LOAD(PFNGLCREATEFRAMEBUFFERSPROC, glCreateFramebuffers);
    LOAD(PFNGLDELETEFRAMEBUFFERSPROC, glDeleteFramebuffers);
    LOAD(PFNGLNAMEDFRAMEBUFFERTEXTUREPROC, glNamedFramebufferTexture);
    LOAD(PFNGLNAMEDFRAMEBUFFERDRAWBUFFERSPROC, glNamedFramebufferDrawBuffers);
    LOAD(PFNGLBINDFRAMEBUFFERPROC, glBindFramebuffer);
    LOAD(PFNGLCREATEVERTEXARRAYSPROC, glCreateVertexArrays);
    LOAD(PFNGLDELETEVERTEXARRAYSPROC, glDeleteVertexArrays);
    LOAD(PFNGLBINDVERTEXARRAYPROC, glBindVertexArray);
    LOAD(PFNGLUNIFORMMATRIX4FVPROC, glUniformMatrix4fv);
    LOAD(PFNGLCREATEBUFFERSPROC, glCreateBuffers);
    LOAD(PFNGLNAMEDBUFFERSTORAGEPROC, glNamedBufferStorage);
    LOAD(PFNGLDELETEBUFFERSPROC, glDeleteBuffers);
    LOAD(PFNGLVERTEXARRAYVERTEXBUFFERPROC, glVertexArrayVertexBuffer);
    LOAD(PFNGLVERTEXARRAYATTRIBFORMATPROC, glVertexArrayAttribFormat);
    LOAD(PFNGLVERTEXARRAYATTRIBBINDINGPROC, glVertexArrayAttribBinding);
    LOAD(PFNGLENABLEVERTEXARRAYATTRIBPROC, glEnableVertexArrayAttrib);
    LOAD(PFNGLVERTEXARRAYELEMENTBUFFERPROC, glVertexArrayElementBuffer);
    LOAD(PFNGLCREATERENDERBUFFERSPROC, glCreateRenderbuffers);
    LOAD(PFNGLNAMEDRENDERBUFFERSTORAGEPROC, glNamedRenderbufferStorage);
    LOAD(PFNGLNAMEDFRAMEBUFFERRENDERBUFFERPROC, glNamedFramebufferRenderbuffer);
    LOAD(PFNGLDELETERENDERBUFFERSPROC, glDeleteRenderbuffers);
    LOAD(PFNGLCOPYIMAGESUBDATAPROC, glCopyImageSubData);

#undef LOAD

    return missing == 0;
}
