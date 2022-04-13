#include "metGL.h"
#include "Debug.h"

PFNGLATTACHSHADERPROC glAttachShader;
PFNGLBINDBUFFERPROC glBindBuffer;
PFNGLBINDVERTEXARRAYPROC glBindVertexArray;
PFNGLBUFFERDATAPROC glBufferData;
PFNGLCOMPILESHADERPROC glCompileShader;
PFNGLCREATEPROGRAMPROC glCreateProgram;
PFNGLCREATESHADERPROC glCreateShader;
PFNGLDELETEBUFFERSPROC glDeleteBuffers;
PFNGLDELETEPROGRAMPROC glDeleteProgram;
PFNGLDELETESHADERPROC glDeleteShader;
PFNGLDELETEVERTEXARRAYSPROC glDeleteVertexArrays;
PFNGLDETACHSHADERPROC glDetachShader;
PFNGLENABLEVERTEXATTRIBARRAYPROC glEnableVertexAttribArray;
PFNGLGENBUFFERSPROC glGenBuffers;
PFNGLGENVERTEXARRAYSPROC glGenVertexArrays;
PFNGLGETATTRIBLOCATIONPROC glGetAttribLocation;
PFNGLGETPROGRAMINFOLOGPROC glGetProgramInfoLog;
PFNGLGETPROGRAMIVPROC glGetProgramiv;
PFNGLGETSHADERINFOLOGPROC glGetShaderInfoLog;
PFNGLGETSHADERIVPROC glGetShaderiv;
PFNGLLINKPROGRAMPROC glLinkProgram;
PFNGLSHADERSOURCEPROC glShaderSource;
PFNGLUSEPROGRAMPROC glUseProgram;
PFNGLVERTEXATTRIBPOINTERPROC glVertexAttribPointer;
PFNGLBINDATTRIBLOCATIONPROC glBindAttribLocation;
PFNGLGETUNIFORMLOCATIONPROC glGetUniformLocation;
PFNGLUNIFORMMATRIX4FVPROC glUniformMatrix4fv;
PFNGLACTIVETEXTUREPROC glActiveTexture;
PFNGLUNIFORM1IPROC glUniform1i;
PFNGLGENERATEMIPMAPPROC glGenerateMipmap;
PFNGLDISABLEVERTEXATTRIBARRAYPROC glDisableVertexAttribArray;
PFNGLUNIFORM2FVPROC glUniform2fv;
PFNGLUNIFORM3FVPROC glUniform3fv;
PFNGLUNIFORM4FVPROC glUniform4fv;
PFNGLBUFFERSUBDATAPROC glBufferSubData;

#ifdef _WINDOWS

PFNWGLCHOOSEPIXELFORMATARBPROC wglChoosePixelFormatARB;
PFNWGLCREATECONTEXTATTRIBSARBPROC wglCreateContextAttribsARB;
PFNWGLSWAPINTERVALEXTPROC wglSwapIntervalEXT;

#define LOAD_GL_EXTENSION(type, fn) fn = (type)wglGetProcAddress(#fn); if (fn == nullptr) {dbglog("Unable to GetProcAddres: " << #fn); return false;} 
bool LoadGLExtensions()
{
    //create a minimum window class
    HINSTANCE instance = GetModuleHandle(0);

    WNDCLASS wc = {};
    wc.hInstance = instance;
    wc.style = CS_OWNDC;
    wc.lpszClassName = TEXT("tempclass");
    wc.lpfnWndProc = DefWindowProc;

    if (!RegisterClass(&wc))
    {
        dbglog("Failed to register class");
        return false;
    }

    HWND tempWindow = {};
    tempWindow = CreateWindow(
        TEXT("tempclass"),
        TEXT("MyTempWindow"),
        WS_POPUP,
        0, 0,
        640, 480,
        0, 0, instance, 0
    );

    if (tempWindow == NULL)
    {
        dbglog("Failed to create window");
        return false;
    }

    ShowWindow(tempWindow, SW_HIDE);

    //initialize extensions
    HDC device = GetDC(tempWindow);
    if (device == 0)
    {
        dbglog("Faied to get device");
        return false;
    }

    {
        PIXELFORMATDESCRIPTOR pixelFormat = {};
        if (!SetPixelFormat(device, 1, &pixelFormat))
        {
            dbglog("Failed to set pixel format");
            return false;
        }
    }

    HGLRC render = wglCreateContext(device);
    if (render == 0)
    {
        dbglog("Failed to create renderer");
        return false;
    }

    if (!wglMakeCurrent(device, render))
    {
        dbglog("Failed to make current context");
        return false;
    }

    // load our extensions
    {
        LOAD_GL_EXTENSION(PFNWGLCHOOSEPIXELFORMATARBPROC, wglChoosePixelFormatARB);
        LOAD_GL_EXTENSION(PFNWGLCREATECONTEXTATTRIBSARBPROC, wglCreateContextAttribsARB);
        LOAD_GL_EXTENSION(PFNWGLSWAPINTERVALEXTPROC, wglSwapIntervalEXT);

        LOAD_GL_EXTENSION(PFNGLATTACHSHADERPROC, glAttachShader);
        LOAD_GL_EXTENSION(PFNGLBINDBUFFERPROC, glBindBuffer);
        LOAD_GL_EXTENSION(PFNGLBINDVERTEXARRAYPROC, glBindVertexArray);
        LOAD_GL_EXTENSION(PFNGLBUFFERDATAPROC, glBufferData);
        LOAD_GL_EXTENSION(PFNGLCOMPILESHADERPROC, glCompileShader);
        LOAD_GL_EXTENSION(PFNGLCREATEPROGRAMPROC, glCreateProgram);
        LOAD_GL_EXTENSION(PFNGLCREATESHADERPROC, glCreateShader);
        LOAD_GL_EXTENSION(PFNGLDELETEBUFFERSPROC, glDeleteBuffers);
        LOAD_GL_EXTENSION(PFNGLDELETEPROGRAMPROC, glDeleteProgram);
        LOAD_GL_EXTENSION(PFNGLDELETESHADERPROC, glDeleteShader);
        LOAD_GL_EXTENSION(PFNGLDELETEVERTEXARRAYSPROC, glDeleteVertexArrays);
        LOAD_GL_EXTENSION(PFNGLDETACHSHADERPROC, glDetachShader);
        LOAD_GL_EXTENSION(PFNGLENABLEVERTEXATTRIBARRAYPROC, glEnableVertexAttribArray);
        LOAD_GL_EXTENSION(PFNGLGENBUFFERSPROC, glGenBuffers);
        LOAD_GL_EXTENSION(PFNGLGENVERTEXARRAYSPROC, glGenVertexArrays);
        LOAD_GL_EXTENSION(PFNGLGETATTRIBLOCATIONPROC, glGetAttribLocation);
        LOAD_GL_EXTENSION(PFNGLGETPROGRAMINFOLOGPROC, glGetProgramInfoLog);
        LOAD_GL_EXTENSION(PFNGLGETPROGRAMIVPROC, glGetProgramiv);
        LOAD_GL_EXTENSION(PFNGLGETSHADERINFOLOGPROC, glGetShaderInfoLog);
        LOAD_GL_EXTENSION(PFNGLGETSHADERIVPROC, glGetShaderiv);
        LOAD_GL_EXTENSION(PFNGLLINKPROGRAMPROC, glLinkProgram);
        LOAD_GL_EXTENSION(PFNGLSHADERSOURCEPROC, glShaderSource);
        LOAD_GL_EXTENSION(PFNGLUSEPROGRAMPROC, glUseProgram);
        LOAD_GL_EXTENSION(PFNGLVERTEXATTRIBPOINTERPROC, glVertexAttribPointer);
        LOAD_GL_EXTENSION(PFNGLBINDATTRIBLOCATIONPROC, glBindAttribLocation);
        LOAD_GL_EXTENSION(PFNGLGETUNIFORMLOCATIONPROC, glGetUniformLocation);
        LOAD_GL_EXTENSION(PFNGLUNIFORMMATRIX4FVPROC, glUniformMatrix4fv);
        LOAD_GL_EXTENSION(PFNGLACTIVETEXTUREPROC, glActiveTexture);
        LOAD_GL_EXTENSION(PFNGLUNIFORM1IPROC, glUniform1i);
        LOAD_GL_EXTENSION(PFNGLGENERATEMIPMAPPROC, glGenerateMipmap);
        LOAD_GL_EXTENSION(PFNGLDISABLEVERTEXATTRIBARRAYPROC, glDisableVertexAttribArray);
        LOAD_GL_EXTENSION(PFNGLUNIFORM2FVPROC, glUniform2fv);
        LOAD_GL_EXTENSION(PFNGLUNIFORM3FVPROC, glUniform3fv);
        LOAD_GL_EXTENSION(PFNGLUNIFORM4FVPROC, glUniform4fv);
        LOAD_GL_EXTENSION(PFNGLBUFFERSUBDATAPROC, glBufferSubData);
    }

    // clean up

    wglMakeCurrent(0, 0);
    wglDeleteContext(render);
    render = 0;
    ReleaseDC(tempWindow, device);
    device = 0;

    DestroyWindow(tempWindow);

    if (!UnregisterClass(wc.lpszClassName, instance))
    {
        dbglog("Failed to unregister class");
        dbglog(GetLastError());
    }

    return true;
}
#undef LOAD_GL_EXTENSION
#endif // _WINDOWS