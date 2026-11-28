#if !defined _OGL_FRAMEBUFFER
#define _OGL_FRAMEBUFFER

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
#include <stdio.h>
#define NOMINMAX // THANKES WINDOWS YOU SHIT ASS OS
#include <windows.h>
#undef far  // THANKS WINDOWS YOU SHIT ASS OS
#undef near // THANKS WINDOWS YOU SHIT ASS OS
#include <gl/gl.h>

#include "texture.h"

typedef struct {
    const char* name;
    uint32_t id;
} glframebuffer_t;

static glframebuffer_t* CreateFramebufferGL(const char* name) {
    glframebuffer_t* buffer = (glframebuffer_t*)malloc(sizeof(glframebuffer_t));

    buffer->name = name;
    glGenFramebuffers(1, &buffer->id);

    return buffer;
}

static void BindFramebufferGL(glframebuffer_t* buffer) {
    glBindFramebuffer(GL_FRAMEBUFFER, buffer->id);
}
static void UnbindFramebufferGL() {
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

static void DeleteFramebufferGL(glframebuffer_t* buffer) {
    glDeleteFramebuffers(1u, &buffer->id);
    free(buffer);
}

static void AttachTextureToFramebufferGL(glframebuffer_t* buffer, gltexture_t* texture) {
    BindFramebufferGL(buffer);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture->id, 0);
    UnbindFramebufferGL();
}

#endif
