#if !defined _OGL_TEXTURE
#define _OGL_TEXTURE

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

typedef struct {
    GLint level;
    GLint internalformat;
    GLsizei width;
    GLsizei height;
    GLint border;
    GLenum format;
    GLenum type;

    uint32_t id;
} gltexture_t;

static gltexture_t* CreateTextureGL(
    GLint level, 
    GLint internalformat, 
    GLsizei width, 
    GLsizei height, 
    GLint border, 
    GLenum format, 
    GLenum type, 

    GLenum pname1, 
    GLint param1, 
    GLenum pname2, 
    GLint param2, 

    void* data
) {
    gltexture_t* texture = (gltexture_t*)malloc(sizeof(gltexture_t));

    texture->level          = level;
    texture->internalformat = internalformat;
    texture->width          = width;
    texture->height         = height;
    texture->border         = border;
    texture->format         = format;
    texture->type           = type;

    glGenTextures(1, &texture->id);
    glBindTexture(GL_TEXTURE_2D, texture->id);
    glTexImage2D(
        GL_TEXTURE_2D, 
        level, 
        internalformat, 
        width, 
        height, 
        border, 
        format, 
        type, 
        data
    );
    glTexParameteri(GL_TEXTURE_2D, pname1, param1);
    glTexParameteri(GL_TEXTURE_2D, pname2, param2);
    glBindTexture(GL_TEXTURE_2D, 0);

    return texture;
}

static void UpdateTextureGL(gltexture_t* texture, void* data) {
    glTextureSubImage2D(
        texture->id, 
        texture->level, 
        0, 
        0, 
        texture->width, 
        texture->height, 
        texture->format, 
        texture->type, 

        data 
    );
}

static void BindTextureGL(gltexture_t* texture) {
    glBindTexture(GL_TEXTURE_2D, texture->id);
}
static void UnindTextureGL() {
    glBindTexture(GL_TEXTURE_2D, 0);
}

static void DeleteTextureGL(gltexture_t* texture) {
    glDeleteTextures(1u, &texture->id);
    free(texture);
}

#endif
