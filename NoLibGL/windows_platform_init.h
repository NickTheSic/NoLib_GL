#pragma once
#include "Debug.h"

#define WGL_DRAW_TO_WINDOW_ARB          0x2001
#define WGL_ACCELERATION_ARB            0x2003
#define WGL_SWAP_METHOD_ARB             0x2007
#define WGL_SUPPORT_OPENGL_ARB          0x2010
#define WGL_DOUBLE_BUFFER_ARB           0x2011
#define WGL_PIXEL_TYPE_ARB              0x2013
#define WGL_COLOR_BITS_ARB              0x2014
#define WGL_DEPTH_BITS_ARB              0x2022
#define WGL_STENCIL_BITS_ARB            0x2023
#define WGL_FULL_ACCELERATION_ARB       0x2027
#define WGL_SWAP_EXCHANGE_ARB  			0x2028
#define WGL_TYPE_RGBA_ARB				0x202B
#define WGL_CONTEXT_MAJOR_VERSION_ARB   0x2091
#define WGL_CONTEXT_MINOR_VERSION_ARB   0x2092

bool
platform_create_window(HWND& window, int w, int h, const TCHAR* name, 
                       WNDPROC WindowProc, void* userdata = nullptr)
{
    HINSTANCE instance = GetModuleHandle(0);

    WNDCLASSEX wc = {};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wc.hInstance = instance;
    wc.lpszClassName = name;
    wc.lpfnWndProc = WindowProc;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hIcon = LoadIcon(instance, IDI_WINLOGO);

    if (!RegisterClassEx(&wc))
    {
        dbglog("Failed to register class");
        return false;
    }

    int x = (GetSystemMetrics(SM_CXSCREEN) - w) / 2;
    int y = (GetSystemMetrics(SM_CYSCREEN) - h) / 2;

    window = CreateWindowEx(WS_EX_APPWINDOW,
        wc.lpszClassName,
        name,
        WS_OVERLAPPEDWINDOW,
        x, y, w + 16, h + 39, // NOTE: Adding values here to make it even to what I pass in
        0, 0, instance,
        userdata /*Can be game data*/);

    if (window == 0)
    {
        dbglog("Failed to create window");
        return false;
    }

    ShowWindow(window, SW_SHOW);
    SetForegroundWindow(window);
    SetFocus(window);

    return true;
}

bool 
init_opengl(HWND window, HDC& device, HGLRC& context)
{
    device = GetDC(window);
    if (device == 0)
    {
        dbglog("Failed to create device");
        return false;
    }
    
    // query for pixel format
    {
        unsigned int formatCount = 0;
        int pixelFormat;
        int attributeListInt[19] = {};
        // Support for OpenGL rendering.
        attributeListInt[0] = WGL_SUPPORT_OPENGL_ARB;
        attributeListInt[1] = TRUE;
        // Support for rendering to a window.
        attributeListInt[2] = WGL_DRAW_TO_WINDOW_ARB;
        attributeListInt[3] = TRUE;
        // Support for hardware acceleration.
        attributeListInt[4] = WGL_ACCELERATION_ARB;
        attributeListInt[5] = WGL_FULL_ACCELERATION_ARB;
        // Support for 24bit color.
        attributeListInt[6] = WGL_COLOR_BITS_ARB;
        attributeListInt[7] = 24;
        // Support for 24 bit depth buffer.
        attributeListInt[8] = WGL_DEPTH_BITS_ARB;
        attributeListInt[9] = 24;
        // Support for double buffer.
        attributeListInt[10] = WGL_DOUBLE_BUFFER_ARB;
        attributeListInt[11] = TRUE;
        // Support for swapping front and back buffer.
        attributeListInt[12] = WGL_SWAP_METHOD_ARB;
        attributeListInt[13] = WGL_SWAP_EXCHANGE_ARB;
        // Support for the RGBA pixel type.
        attributeListInt[14] = WGL_PIXEL_TYPE_ARB;
        attributeListInt[15] = WGL_TYPE_RGBA_ARB;
        // Support for a 8 bit stencil buffer.
        attributeListInt[16] = WGL_STENCIL_BITS_ARB;
        attributeListInt[17] = 8;
        // Null terminate the attribute list.
        attributeListInt[18] = 0;
    
        if (wglChoosePixelFormatARB == NULL)
        {
            dbglog("Unable to wglGetProcAddress: wglChoosePixelFormatARB");
            return false;
        }

        if (!wglChoosePixelFormatARB(device, attributeListInt, NULL, 1, &pixelFormat, &formatCount))
        {
            dbglog("Unable to choose pixel format");
            return false;
        }
    
        // If the video card/display can handle our desired pixel format then we set it as the current one.
        PIXELFORMATDESCRIPTOR pixelFormatDescriptor = {};
        if (!SetPixelFormat(device, pixelFormat, &pixelFormatDescriptor))
        {
            dbglog("Unable to set pixel format");
            return false;
        }
    }
    
    // create opengl 4 rendering context
    {
        int attributeList[5];
        // Set the 4.0 version of OpenGL in the attribute list.
        attributeList[0] = WGL_CONTEXT_MAJOR_VERSION_ARB;
        attributeList[1] = 4;
        attributeList[2] = WGL_CONTEXT_MINOR_VERSION_ARB;
        attributeList[3] = 0;
        // Null terminate the attribute list.
        attributeList[4] = 0;

        if (wglCreateContextAttribsARB == NULL)
        {
            dbglog("Unable to wglGetProcAddress: wglCreateContextAttribsARB");
            return false;
        }

        context = wglCreateContextAttribsARB(device, 0, attributeList);
        if (context == NULL)
        {
            dbglog("Renderer context was null");
            return false;
        }
    }
    
    if (!wglMakeCurrent(device, context))
    {
        dbglog("Failed to make context current");
        return false;
    }
    
    // Set the depth buffer to be entirely cleared to 1.0 values.
    glClearDepth(1.0f);
    // Set the polygon winding to front facing for the left handed system.
    glFrontFace(GL_CCW);
    glCullFace(GL_BACK);

    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    glEnable( GL_BLEND 
            | GL_CULL_FACE 
            | GL_DEPTH_TEST
            );

    // Get the name of the video card.
    {
        char* rendererString;
        rendererString = (char*)glGetString(GL_RENDERER);
        if (rendererString) dbglog(rendererString);
    }
    
    //vsync
    wglSwapIntervalEXT(1);
    
    return true;
}
