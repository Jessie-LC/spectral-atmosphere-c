#if !defined _OGL_WINDOW
#define _OGL_WINDOW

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
#include <stdlib.h>
#define NOMINMAX // THANKES WINDOWS YOU SHIT ASS OS
#include <windows.h>
#undef far  // THANKS WINDOWS YOU SHIT ASS OS
#undef near // THANKS WINDOWS YOU SHIT ASS OS
#include <gl/gl.h>

#include "gl/glcorearb.h"
#include "gl/wglext.h"

#include "loader.h"

typedef struct {
    uint32_t resolution[2];
    uint32_t position[2];
    bool windowed;
} config_t;

typedef struct {
    // 48 bytes
    MSG messageHandle;

    // 20 bytes
    config_t cfg;

    // These are all 8 bytes
    LPTSTR windowClass;
    HGLRC renderingContext;
    HDC deviceContext;
    HWND windowHandle;
    double currentT;
    double startT;

    // 4 bytes
    DWORD style;
    const wchar_t* name;

    // 1 byte
    bool active;
} glwindow_t;

static LRESULT CALLBACK WindowProcedure(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch(message) {
        case WM_KEYDOWN : {
            if (wParam == VK_ESCAPE) {
                PostQuitMessage(0);
            }
            return 0;
        }
        case WM_CLOSE : {
            PostQuitMessage(0);
            return 0;
        }
        default : {
            return DefWindowProc(hWnd, message, wParam, lParam);
        }
    }
}

static ATOM RegisterClassGL(HINSTANCE instance) {
    WNDCLASSEX wcex;
    ZeroMemory(&wcex, sizeof(wcex));
    wcex.cbSize        = sizeof(wcex);
    wcex.style         = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wcex.lpfnWndProc   = WindowProcedure;
    wcex.hInstance     = instance;
    wcex.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wcex.lpszClassName = L"OGLClass";
    return RegisterClassEx(&wcex);
}

void APIENTRY DebugOutputGL(
    GLenum source, 
    GLenum type, 
    unsigned int id, 
    GLenum severity, 
    GLsizei length, 
    const char *message, 
    const void *userParam
) {
    printf("%s\n", message);
}

static glwindow_t* CreateWindowGL(
    const wchar_t* name, 
    HINSTANCE instance, 
    config_t config 
) {
    glwindow_t* window = (glwindow_t*)malloc(sizeof(glwindow_t)); // Allocate memory for pointer

    window->name        = name;
    window->cfg         = config;
    window->active      = false;
    window->style       = WS_CAPTION | WS_SYSMENU | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | WS_OVERLAPPEDWINDOW;
    window->windowClass = MAKEINTATOM(RegisterClassGL(instance));

    HWND fakeWnd = CreateWindowEx(
        WS_EX_APPWINDOW, 
        window->windowClass, 
        L"Fake Window", 
        WS_CLIPSIBLINGS | WS_CLIPCHILDREN, 
        0, 
        0, 
        1, 
        1, 
        NULL, 
        NULL, 
        instance, 
        NULL 
    );
    HDC fakeDC = GetDC(fakeWnd);

    PIXELFORMATDESCRIPTOR fakePFD;
    ZeroMemory(&fakePFD, sizeof(fakePFD));
    fakePFD.nSize      = sizeof(fakePFD);
    fakePFD.nVersion   = 1;
    fakePFD.dwFlags    = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    fakePFD.iPixelType = PFD_TYPE_RGBA;
    fakePFD.cColorBits = 32;
    fakePFD.cAlphaBits = 8;
    fakePFD.cDepthBits = 24;

    int fakePFID = ChoosePixelFormat(fakeDC, &fakePFD);
    SetPixelFormat(fakeDC, fakePFID, &fakePFD);

    HGLRC fakeRC = wglCreateContext(fakeDC);
    wglMakeCurrent(fakeDC, fakeRC);

    PFNWGLCHOOSEPIXELFORMATARBPROC wglChoosePixelFormatARB;
    wglChoosePixelFormatARB = LoadFunctionWGL(PFNWGLCHOOSEPIXELFORMATARBPROC, "wglChoosePixelFormatARB");
    PFNWGLCREATECONTEXTATTRIBSARBPROC wglCreateContextAttribsARB;
    wglCreateContextAttribsARB = LoadFunctionWGL(PFNWGLCREATECONTEXTATTRIBSARBPROC, "wglCreateContextAttribsARB");

    wglMakeCurrent(fakeDC, NULL);
    wglDeleteContext(fakeRC);
    ReleaseDC(fakeWnd, fakeDC);
    DestroyWindow(fakeWnd);

    RECT client = { 0, 0, (long)window->cfg.resolution[0], (long)window->cfg.resolution[1] };
    AdjustWindowRect(&client, window->style, false);
    window->cfg.resolution[0] = client.right - client.left;
    window->cfg.resolution[1] = client.bottom - client.top;
    window->windowHandle = CreateWindowEx(
        WS_EX_APPWINDOW, 
        window->windowClass, 
        name, 
        window->style, 
        window->cfg.position[0], 
        window->cfg.position[1], 
        window->cfg.resolution[0], 
        window->cfg.resolution[1], 
        NULL, 
        NULL, 
        instance, 
        NULL 
    );
    if (window->windowHandle == NULL) {
        printf("ERROR : FAILED TO CREATE WINDOW %lu", GetLastError());
        return NULL;
    }

    window->deviceContext = GetDC(window->windowHandle);
    if (window->deviceContext == NULL) {
        printf("ERROR : FAILED TO GET DEVICE CONTEXT FOR WINDOW %lu", GetLastError());
        return NULL;
    }

    const int pixelAttributes[] = {
        WGL_DRAW_TO_WINDOW_ARB, GL_TRUE, 
        WGL_SUPPORT_OPENGL_ARB, GL_TRUE, 
        WGL_DOUBLE_BUFFER_ARB, GL_TRUE, 
        WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB, 
        WGL_ACCELERATION_ARB, WGL_FULL_ACCELERATION_ARB, 
        WGL_COLOR_BITS_ARB, 32, 
        WGL_ALPHA_BITS_ARB, 8, 
        WGL_DEPTH_BITS_ARB, 24, 
        WGL_STENCIL_BITS_ARB, 8, 
        WGL_SAMPLE_BUFFERS_ARB, GL_TRUE, 
        WGL_SAMPLES_ARB, 4, 
        0 
    };
    int32_t pixelFormatID;
    uint32_t numFormats;
    bool status = wglChoosePixelFormatARB(window->deviceContext, pixelAttributes, NULL, 1, &pixelFormatID, &numFormats);
    if (status == false || numFormats == 0u) {
        printf("ERROR : FAILED TO CHOOSE PIXEL FORMAT %lu", GetLastError());
        return NULL;
    }

    PIXELFORMATDESCRIPTOR pfd;
    DescribePixelFormat(window->deviceContext, pixelFormatID, sizeof(pfd), &pfd);
    SetPixelFormat(window->deviceContext, pixelFormatID, &pfd);

    const int major = 4;
    const int minor = 6;
    const int contextAttributes[] = {
        WGL_CONTEXT_MAJOR_VERSION_ARB, major, 
        WGL_CONTEXT_MINOR_VERSION_ARB, minor, 
        WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB, 
        0 
    };
    window->renderingContext = wglCreateContextAttribsARB(window->deviceContext, 0, contextAttributes);
    if (window->renderingContext == NULL) {
        printf("ERROR : FAILED TO CREATE RENDERING CONTEXT %lu", GetLastError());
        return NULL;
    }
    wglMakeCurrent(window->deviceContext, window->renderingContext);

    ShowWindow(window->windowHandle, true);

    window->startT   = 0.0;
    window->currentT = 0.0;
    window->active   = true;

    LoadRequiredFunctionsGL();

    #ifndef NDEBUG
    glEnable(GL_DEBUG_OUTPUT);
    glDebugMessageCallback(&DebugOutputGL, NULL);
    glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, NULL, GL_TRUE);
    #endif

    return window;
}

static void DeleteWindowGL(glwindow_t* window) {
    wglMakeCurrent(window->deviceContext, NULL);
    wglDeleteContext(window->renderingContext);
    ReleaseDC(window->windowHandle, window->deviceContext);
    DestroyWindow(window->windowHandle);
    free(window);
}

static void PollEventsGL(glwindow_t* window) {
    if (PeekMessage(&window->messageHandle, NULL, 0, 0, PM_REMOVE)) {
        if (window->messageHandle.message == WM_QUIT) {
            window->active = false;
        }
        TranslateMessage(&window->messageHandle);
        DispatchMessage(&window->messageHandle);
    }
}

#endif
