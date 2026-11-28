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

#include <stdio.h>
#include <stdint.h>
#include <string.h>

#include "./opengl/window.h"
#include "./opengl/shader.h"
#include "./opengl/texture.h"
#include "./opengl/framebuffer.h"

int main(int argc, char** argv) {
    int32_t   resX = 512;
    int32_t   resY = 512;
    int32_t   posX = 512;
    int32_t   posY = 512;
    int32_t fbResX = 512;
    int32_t fbResY = 512;

    if (argc >= 2) resX   = atoi(argv[1]);
    if (argc >= 3) resY   = atoi(argv[2]);
    if (argc >= 4) posX   = atoi(argv[3]);
    if (argc >= 5) posY   = atoi(argv[4]);
    if (argc >= 6) fbResX = atoi(argv[5]);
    if (argc >= 7) fbResY = atoi(argv[6]);

    int resolution[2] = { fbResX, fbResY };

    HINSTANCE instance = (HINSTANCE)GetModuleHandle(NULL);

    config_t config = {
        { 512, 512 }, 
        { 512, 512 }, 

        true 
    };

    glwindow_t* window = CreateWindowGL(L"Spectral Atmosphere Renderer", instance, config);

    float* cie1931Data = (float*)malloc(sizeof(float)*3*471*2);
    FILE*  cie1931File = fopen("./assets/textures/spectral/CIE1931.dat", "rb");
    size_t cieDataSize = 0;
    fseek(cie1931File, 0L, SEEK_END);
    cieDataSize = ftell(cie1931File);
    rewind(cie1931File);
    fread((void*)cie1931Data, sizeof(float), cieDataSize/sizeof(float), cie1931File);
    fclose(cie1931File);

    gltexture_t* cie1931Texture = CreateTextureGL(
 		0, 
 		GL_RGB32F, 
 		471, 
 		2, 
 		0, 
 		GL_RGB, 
 		GL_FLOAT, 

		GL_TEXTURE_MIN_FILTER, 
		GL_NEAREST, 
		GL_TEXTURE_MAG_FILTER, 
		GL_NEAREST, 

		NULL 
    );

    uint32_t renderBuffer;
    glCreateBuffers(1, &renderBuffer);
    float* bufferValue = (float*)malloc(sizeof(float)*(resolution[0]*resolution[1]*4));
    glNamedBufferStorage(renderBuffer, sizeof(float)*resolution[0]*resolution[1]*4, (const void*)&bufferValue[0], GL_DYNAMIC_STORAGE_BIT);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, renderBuffer);

    uint32_t framesBuffer;
    glCreateBuffers(1, &framesBuffer);
    uint32_t* uintValue = (uint32_t*)malloc(sizeof(uint32_t)*(resolution[0]*resolution[1]));
    glNamedBufferStorage(framesBuffer, sizeof(uint32_t)*resolution[0]*resolution[1], (const void*)&uintValue[0], GL_DYNAMIC_STORAGE_BIT);
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, framesBuffer);

    glshader_t*   outVertex = CreateShader("./assets/shaders/vert.vsh", "output-vertex", GL_VERTEX_SHADER);
    glshader_t* outFragment = CreateShader("./assets/shaders/final.fsh", "output-fragment", GL_FRAGMENT_SHADER);
    if (outVertex == NULL) {
        return 1;
    }
    if (outFragment == NULL) {
        return 1;
    }

    glshader_t* atmosCompute = CreateShader("./assets/shaders/render.csh", "atmosphere-trace", GL_COMPUTE_SHADER);
    if (atmosCompute == NULL) {
        return 1;
    }

    glprogram_t* atmosphere = CreateProgram("atmosphere");
    AttachToProgram(atmosphere, atmosCompute);
    UseProgram(atmosphere);
    SetUniformIVec2(atmosphere, "RenderResolution", resolution);
    SetUniformInt(atmosphere, "CIETexture", 0);

    glprogram_t* out = CreateProgram("output");
    AttachToProgram(out, outVertex);
    AttachToProgram(out, outFragment);
    UseProgram(out);
    SetUniformIVec2(out, "RenderResolution", resolution);
    // SetUniformInt(out, "RenderTexture", 0);

    uint32_t triVBO;
    uint32_t triVAO;
    static const float triVertices[] = {
        // positions   // texture coordinates
        -3.0f,  1.0f,  -1.0f,  1.0f,
         1.0f, -3.0f,   1.0f, -1.0f,
         1.0f,  1.0f,   1.0f,  1.0f
    };
	glGenVertexArrays(1, &triVAO);
	glGenBuffers(1, &triVBO);
	glBindVertexArray(triVAO);
	glBindBuffer(GL_ARRAY_BUFFER, triVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(triVertices), triVertices, GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));

    glDisable(GL_DEPTH_TEST);

    while(window->active) {
        {
            glClearColor(0.1f, 0.1f, 1.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            UpdateTextureGL(cie1931Texture, &cie1931Data[0]);

            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, cie1931Texture->id);

            UseProgram(atmosphere);
            glDispatchCompute(32u, 32u, 1u);
            glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);

            RECT rect;
            if (GetClientRect(window->windowHandle, &rect) == 0) {
                window->active = false;
            }
            uint32_t  fbWidth = rect.right - rect.left;
            uint32_t fbHeight = rect.bottom - rect.top;
            int framebufferSize[2] = { (int)fbWidth, (int)fbHeight };
            glBindFramebuffer(GL_FRAMEBUFFER, 0);
            glViewport(0, 0, fbWidth, fbHeight);

            UseProgram(out);
            SetUniformIVec2(out, "FrameResolution", framebufferSize);

            glBindVertexArray(triVAO);
            glDrawArrays(GL_TRIANGLES, 0, 3);
            SwapBuffers(window->deviceContext);
        }
        PollEventsGL(window);
    }

    DeleteProgram(out);

    DeleteWindowGL(window);

    return 0;
}
