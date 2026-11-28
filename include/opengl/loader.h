#if !defined _OGL_FUNCTION_LOADER
#define _OGL_FUNCTION_LOADER

/*
MIT License

Copyright (c) 2026 Jessie-LC

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include <stdint.h>
#include <stdlib.h>
#define NOMINMAX // THANKES WINDOWS YOU SHIT ASS OS
#include <windows.h>
#undef far  // THANKS WINDOWS YOU SHIT ASS OS
#undef near // THANKS WINDOWS YOU SHIT ASS OS
#include <gl/gl.h>

#define LoadFunctionWGL(type, name) (type)wglGetProcAddress(name)

// Buffer Management
static PFNGLGENBUFFERSPROC glGenBuffers;
static PFNGLBINDBUFFERPROC glBindBuffer;
static PFNGLGENFRAMEBUFFERSPROC glGenFramebuffers;
static PFNGLBINDFRAMEBUFFERPROC glBindFramebuffer;
static PFNGLFRAMEBUFFERTEXTURE2DPROC glFramebufferTexture2D;
static PFNGLGENRENDERBUFFERSPROC glGenRenderbuffers;
static PFNGLBINDRENDERBUFFERPROC glBindRenderbuffer;
static PFNGLRENDERBUFFERSTORAGEPROC glRenderbufferStorage;
static PFNGLFRAMEBUFFERRENDERBUFFERPROC glFramebufferRenderbuffer;
static PFNGLDELETEFRAMEBUFFERSPROC glDeleteFramebuffers;
static PFNGLDELETERENDERBUFFERSPROC glDeleteRenderbuffers;
static PFNGLBINDVERTEXARRAYPROC glBindVertexArray;
static PFNGLBUFFERDATAPROC glBufferData;
static PFNGLENABLEVERTEXATTRIBARRAYPROC glEnableVertexAttribArray;
static PFNGLVERTEXATTRIBPOINTERPROC glVertexAttribPointer;
static PFNGLGENVERTEXARRAYSPROC glGenVertexArrays;
static PFNGLACTIVETEXTUREPROC glActiveTexture;
static PFNGLTEXTURESUBIMAGE2DPROC glTextureSubImage2D;
static PFNGLCREATETEXTURESPROC glCreateTextures;
static PFNGLNAMEDBUFFERSTORAGEPROC glNamedBufferStorage;
static PFNGLCREATEBUFFERSPROC glCreateBuffers;
static PFNGLBINDBUFFERBASEPROC glBindBufferBase;

// Shader Compilation and Management
static PFNGLCOMPILESHADERPROC glCompileShader;
static PFNGLCREATESHADERPROC glCreateShader;
static PFNGLDELETESHADERPROC glDeleteShader;
static PFNGLSHADERSOURCEPROC glShaderSource;
static PFNGLCREATEPROGRAMPROC glCreateProgram;
static PFNGLDELETEPROGRAMPROC glDeleteProgram;
static PFNGLATTACHSHADERPROC glAttachShader;
static PFNGLDETACHSHADERPROC glDetachShader;
static PFNGLLINKPROGRAMPROC glLinkProgram;
static PFNGLUSEPROGRAMPROC glUseProgram;
static PFNGLGETSHADERIVPROC glGetShaderiv;
static PFNGLGETPROGRAMIVPROC glGetProgramiv;
static PFNGLGETSHADERINFOLOGPROC glGetShaderInfoLog;
static PFNGLGETPROGRAMINFOLOGPROC glGetProgramInfoLog;
static PFNGLISPROGRAMPROC glIsProgram;
static PFNGLISSHADERPROC glIsShader;
static PFNGLDISPATCHCOMPUTEPROC glDispatchCompute;
static PFNGLMEMORYBARRIERPROC glMemoryBarrier;
static PFNGLNAMEDSTRINGARBPROC glNamedStringARB;
static PFNGLCOMPILESHADERINCLUDEARBPROC glCompileShaderIncludeARB;

// Shader Uniform Management
static PFNGLGETUNIFORMLOCATIONPROC glGetUniformLocation;
static PFNGLUNIFORM1FPROC glUniform1f;
static PFNGLUNIFORM2FPROC glUniform2f;
static PFNGLUNIFORM3FPROC glUniform3f;
static PFNGLUNIFORM4FPROC glUniform4f;
static PFNGLUNIFORM1IPROC glUniform1i;
static PFNGLUNIFORM2IPROC glUniform2i;
static PFNGLUNIFORM3IPROC glUniform3i;
static PFNGLUNIFORM4IPROC glUniform4i;
static PFNGLUNIFORM1UIPROC glUniform1ui;
static PFNGLUNIFORM2UIPROC glUniform2ui;
static PFNGLUNIFORM3UIPROC glUniform3ui;
static PFNGLUNIFORM4UIPROC glUniform4ui;

// Debugging
static PFNGLDEBUGMESSAGECALLBACKPROC glDebugMessageCallback;
static PFNGLDEBUGMESSAGECONTROLPROC glDebugMessageControl;

static void LoadRequiredFunctionsGL() {
    glGenBuffers              = LoadFunctionWGL(PFNGLGENBUFFERSPROC, "glGenBuffers");
    glBindBuffer              = LoadFunctionWGL(PFNGLBINDBUFFERPROC, "glBindBuffer");
    glGenFramebuffers         = LoadFunctionWGL(PFNGLGENFRAMEBUFFERSPROC, "glGenFramebuffers");
    glBindFramebuffer         = LoadFunctionWGL(PFNGLBINDFRAMEBUFFERPROC, "glBindFramebuffer");
    glFramebufferTexture2D    = LoadFunctionWGL(PFNGLFRAMEBUFFERTEXTURE2DPROC, "glFramebufferTexture2D");
    glGenRenderbuffers        = LoadFunctionWGL(PFNGLGENRENDERBUFFERSPROC, "glGenRenderbuffers");
    glBindRenderbuffer        = LoadFunctionWGL(PFNGLBINDRENDERBUFFERPROC, "glBindRenderbuffer");
    glRenderbufferStorage     = LoadFunctionWGL(PFNGLRENDERBUFFERSTORAGEPROC, "glRenderbufferStorage");
    glFramebufferRenderbuffer = LoadFunctionWGL(PFNGLFRAMEBUFFERRENDERBUFFERPROC, "glFramebufferRenderbuffer");
    glDeleteFramebuffers      = LoadFunctionWGL(PFNGLDELETEFRAMEBUFFERSPROC, "glDeleteFramebuffers");
    glDeleteRenderbuffers     = LoadFunctionWGL(PFNGLDELETERENDERBUFFERSPROC, "glDeleteRenderbuffers");
    glCompileShader           = LoadFunctionWGL(PFNGLCOMPILESHADERPROC, "glCompileShader");
    glCreateShader            = LoadFunctionWGL(PFNGLCREATESHADERPROC, "glCreateShader");
    glShaderSource            = LoadFunctionWGL(PFNGLSHADERSOURCEPROC, "glShaderSource");
    glCreateProgram           = LoadFunctionWGL(PFNGLCREATEPROGRAMPROC, "glCreateProgram");
    glDeleteProgram           = LoadFunctionWGL(PFNGLDELETEPROGRAMPROC, "glDeleteProgram");
    glAttachShader            = LoadFunctionWGL(PFNGLATTACHSHADERPROC, "glAttachShader");
    glLinkProgram             = LoadFunctionWGL(PFNGLLINKPROGRAMPROC, "glLinkProgram");
    glDeleteShader            = LoadFunctionWGL(PFNGLDELETESHADERPROC, "glDeleteShader");
    glUseProgram              = LoadFunctionWGL(PFNGLUSEPROGRAMPROC, "glUseProgram");
    glDetachShader            = LoadFunctionWGL(PFNGLDETACHSHADERPROC, "glDetachShader");
    glGetShaderiv             = LoadFunctionWGL(PFNGLGETSHADERIVPROC, "glGetShaderiv");
    glGetShaderInfoLog        = LoadFunctionWGL(PFNGLGETSHADERINFOLOGPROC, "glGetShaderInfoLog");
    glGetProgramiv            = LoadFunctionWGL(PFNGLGETPROGRAMIVPROC, "glGetProgramiv");
    glGetProgramInfoLog       = LoadFunctionWGL(PFNGLGETPROGRAMINFOLOGPROC, "glGetProgramInfoLog");
    glGetUniformLocation      = LoadFunctionWGL(PFNGLGETUNIFORMLOCATIONPROC, "glGetUniformLocation");
    glUniform1f               = LoadFunctionWGL(PFNGLUNIFORM1FPROC, "glUniform1f");
    glUniform2f               = LoadFunctionWGL(PFNGLUNIFORM2FPROC, "glUniform2f");
    glUniform3f               = LoadFunctionWGL(PFNGLUNIFORM3FPROC, "glUniform3f");
    glUniform4f               = LoadFunctionWGL(PFNGLUNIFORM4FPROC, "glUniform4f");
    glUniform1i               = LoadFunctionWGL(PFNGLUNIFORM1IPROC, "glUniform1i");
    glUniform2i               = LoadFunctionWGL(PFNGLUNIFORM2IPROC, "glUniform2i");
    glUniform3i               = LoadFunctionWGL(PFNGLUNIFORM3IPROC, "glUniform3i");
    glUniform4i               = LoadFunctionWGL(PFNGLUNIFORM4IPROC, "glUniform4i");
    glUniform1ui              = LoadFunctionWGL(PFNGLUNIFORM1UIPROC, "glUniform1ui");
    glUniform2ui              = LoadFunctionWGL(PFNGLUNIFORM2UIPROC, "glUniform2ui");
    glUniform3ui              = LoadFunctionWGL(PFNGLUNIFORM3UIPROC, "glUniform3ui");
    glUniform4ui              = LoadFunctionWGL(PFNGLUNIFORM4UIPROC, "glUniform4ui");
    glBindVertexArray         = LoadFunctionWGL(PFNGLBINDVERTEXARRAYPROC, "glBindVertexArray");
    glBufferData              = LoadFunctionWGL(PFNGLBUFFERDATAPROC, "glBufferData");
    glEnableVertexAttribArray = LoadFunctionWGL(PFNGLENABLEVERTEXATTRIBARRAYPROC, "glEnableVertexAttribArray");
    glVertexAttribPointer     = LoadFunctionWGL(PFNGLVERTEXATTRIBPOINTERPROC, "glVertexAttribPointer");
    glGenVertexArrays         = LoadFunctionWGL(PFNGLGENVERTEXARRAYSPROC, "glGenVertexArrays");
    glActiveTexture           = LoadFunctionWGL(PFNGLACTIVETEXTUREPROC, "glActiveTexture");
    glIsProgram               = LoadFunctionWGL(PFNGLISPROGRAMPROC, "glIsProgram");
    glIsShader                = LoadFunctionWGL(PFNGLISSHADERPROC, "glIsShader");
    glDispatchCompute         = LoadFunctionWGL(PFNGLDISPATCHCOMPUTEPROC, "glDispatchCompute");
    glMemoryBarrier           = LoadFunctionWGL(PFNGLMEMORYBARRIERPROC, "glMemoryBarrier");
    glTextureSubImage2D       = LoadFunctionWGL(PFNGLTEXTURESUBIMAGE2DPROC, "glTextureSubImage2D");
    glDebugMessageCallback    = LoadFunctionWGL(PFNGLDEBUGMESSAGECALLBACKPROC, "glDebugMessageCallback");
    glDebugMessageControl     = LoadFunctionWGL(PFNGLDEBUGMESSAGECONTROLPROC, "glDebugMessageControl");
    glCreateTextures          = LoadFunctionWGL(PFNGLCREATETEXTURESPROC, "glCreateTextures");
    glNamedBufferStorage      = LoadFunctionWGL(PFNGLNAMEDBUFFERSTORAGEPROC, "glNamedBufferStorage");
    glCreateBuffers           = LoadFunctionWGL(PFNGLCREATEBUFFERSPROC, "glCreateBuffers");
    glBindBufferBase          = LoadFunctionWGL(PFNGLBINDBUFFERBASEPROC, "glBindBufferBase");
    glNamedStringARB          = LoadFunctionWGL(PFNGLNAMEDSTRINGARBPROC, "glNamedStringARB");
    glCompileShaderIncludeARB = LoadFunctionWGL(PFNGLCOMPILESHADERINCLUDEARBPROC, "glCompileShaderIncludeARB");
}

#endif
