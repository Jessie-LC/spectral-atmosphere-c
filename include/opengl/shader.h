#if !defined _OGL_SHADER
#define _OGL_SHADER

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
    const char* name;
    char* code;
    uint32_t type;
    uint32_t id;
} glshader_t;
typedef struct {
    const char* name;
    uint32_t id;
} glprogram_t;

static glshader_t* CreateShader(const char* path, const char* name, uint32_t type) {
    glshader_t* shader = (glshader_t*)malloc(sizeof(glshader_t));

    shader->name = name;

    FILE *fp;
    long size;
    fp = fopen(path, "r");
    if (!fp) {
        printf("ERROR : SHADER FAILED TO LOAD FROM FILE");
        return NULL;
    }

    fseek(fp, 0L, SEEK_END);
    size = ftell(fp);
    rewind(fp);

    shader->code = (char*)malloc(sizeof(char[size+1]));
    fread((void*)shader->code, sizeof(char), size, fp);
    fclose(fp);
    shader->code[size] = '\0'; // Slap the null terminator at the end of the loaded file

    shader->id = glCreateShader(type);
    glShaderSource(shader->id, 1, (const char* const*)&shader->code, NULL);
    glCompileShader(shader->id);

    /*
    // This shit randomly crashes if there is no error
    int32_t success = 1;
    glGetShaderiv(shader->id, GL_COMPILE_STATUS, &success);
    if (success == 0) {
        int32_t shaderInfoLogLength;
        glGetShaderiv(shader->id, GL_INFO_LOG_LENGTH, &shaderInfoLogLength);
        char* infoLog = (char*)malloc(sizeof(char)*shaderInfoLogLength);
        glGetShaderInfoLog(shader->id, shaderInfoLogLength, NULL, infoLog);
        printf("%s", infoLog);
        free(infoLog);
    }
    */

    return shader;
}

static glprogram_t* CreateProgram(const char* name) {
    glprogram_t* program = (glprogram_t*)malloc(sizeof(glprogram_t));

    program->name = name;
    program->id   = glCreateProgram();

    return program;
}

static void AttachToProgram(glprogram_t* program, glshader_t* shader) {
    if (!glIsShader(shader->id)) {
        printf("ERROR : CANNOT ATTACH NON-SHADER OBJECT TO PROGRAM\n");
        return;
    }
    glAttachShader(program->id, shader->id);
    glLinkProgram(program->id);
}
static void DetachFromProgram(glprogram_t* program, glshader_t* shader) {
    if (glIsShader(shader->id)) glDetachShader(program->id, shader->id);
}

static void UseProgram(glprogram_t* program) {
    if (!glIsProgram(program->id)) {
        printf("ERROR : CANNOT USE A NON-PROGRAM OBJECT AS A PROGRAM\n");
        return;
    }
    glUseProgram(program->id);
}

static void DeleteProgram(glprogram_t* program) {
    if (!glIsProgram(program->id)) {
        printf("ERROR : CANNOT DELETE AN OBJECT THAT IS NOT A PROGRAM\n");
        return;
    }
    glDeleteProgram(program->id);
}

static void DeleteShader(glshader_t* shader) {
    if (!glIsShader(shader->id)) {
        printf("ERROR : CANNOT DELETE AN OBJECT THAT IS NOT A SHADER\n");
        return;
    }
    glDeleteShader(shader->id);
    free(shader->code);
}



static void SetUniformFloat(glprogram_t* program, const char* name, float value) {
    glUniform1f(glGetUniformLocation(program->id, name), value);
}
static void SetUniformInt(glprogram_t* program, const char* name, int32_t value) {
    glUniform1i(glGetUniformLocation(program->id, name), value);
}

static void SetUniformFVec2(glprogram_t* program, const char* name, float value[2]) {
    glUniform2f(glGetUniformLocation(program->id, name), value[0], value[1]);
}
static void SetUniformIVec2(glprogram_t* program, const char* name, int32_t value[2]) {
    glUniform2i(glGetUniformLocation(program->id, name), value[0], value[1]);
}
static void SetUniformIVec2_uint(glprogram_t* program, const char* name, uint32_t value[2]) {
    glUniform2i(glGetUniformLocation(program->id, name), value[0], value[1]);
}
static void SetUniformUVec2(glprogram_t* program, const char* name, uint32_t value[2]) {
    glUniform2ui(glGetUniformLocation(program->id, name), value[0], value[1]);
}

static void SetUniformFVec3(glprogram_t* program, const char* name, float value[3]) {
    glUniform3f(glGetUniformLocation(program->id, name), value[0], value[1], value[2]);
}
static void SetUniformIVec3(glprogram_t* program, const char* name, int32_t value[3]) {
    glUniform3i(glGetUniformLocation(program->id, name), value[0], value[1], value[2]);
}

#endif
