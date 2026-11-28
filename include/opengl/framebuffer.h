#if !defined _OGL_FRAMEBUFFER
#define _OGL_FRAMEBUFFER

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
