/* date = April 1st 2022 11:58 pm */

#ifndef _G_L_LOADER_H
#define _G_L_LOADER_H

#include <gl/GL.h>

extern "C"
{
    bool LoadGLExtensions();
} // extern "C"

// You can find the names of all the extensions in the OpenGL 4.0 spec that the Khronos Group maintains
// on their website in the OpenGL 4.0 documentation

constexpr int GL_ARRAY_BUFFER                 =  0x8892;
constexpr int GL_STATIC_DRAW                  =  0x88E4;
constexpr int GL_DYNAMIC_DRAW                 =  0x88E8;
constexpr int GL_FRAGMENT_SHADER              =  0x8B30;
constexpr int GL_VERTEX_SHADER                =  0x8B31;
constexpr int GL_COMPILE_STATUS               =  0x8B81;
constexpr int GL_LINK_STATUS                  =  0x8B82;
constexpr int GL_INFO_LOG_LENGTH              =  0x8B84;
constexpr int GL_TEXTURE0                     =  0x84C0;
constexpr int GL_BGRA                         =  0x80E1;
constexpr int GL_ELEMENT_ARRAY_BUFFER         =  0x8893;

typedef void   (APIENTRY* PFNGLATTACHSHADERPROC) (GLuint program, GLuint shader);
typedef void   (APIENTRY* PFNGLBINDBUFFERPROC) (GLenum target, GLuint buffer);
typedef void   (APIENTRY* PFNGLBINDVERTEXARRAYPROC) (GLuint array);
typedef void   (APIENTRY* PFNGLBUFFERDATAPROC) (GLenum target, ptrdiff_t size, const GLvoid* data, GLenum usage);
typedef void   (APIENTRY* PFNGLCOMPILESHADERPROC) (GLuint shader);
typedef GLuint (APIENTRY* PFNGLCREATEPROGRAMPROC) (void);
typedef GLuint (APIENTRY* PFNGLCREATESHADERPROC) (GLenum type);
typedef void   (APIENTRY* PFNGLDELETEBUFFERSPROC) (GLsizei n, const GLuint* buffers);
typedef void   (APIENTRY* PFNGLDELETEPROGRAMPROC) (GLuint program);
typedef void   (APIENTRY* PFNGLDELETESHADERPROC) (GLuint shader);
typedef void   (APIENTRY* PFNGLDELETEVERTEXARRAYSPROC) (GLsizei n, const GLuint* arrays);
typedef void   (APIENTRY* PFNGLDETACHSHADERPROC) (GLuint program, GLuint shader);
typedef void   (APIENTRY* PFNGLENABLEVERTEXATTRIBARRAYPROC) (GLuint index);
typedef void   (APIENTRY* PFNGLGENBUFFERSPROC) (GLsizei n, GLuint* buffers);
typedef void   (APIENTRY* PFNGLGENVERTEXARRAYSPROC) (GLsizei n, GLuint* arrays);
typedef GLint  (APIENTRY* PFNGLGETATTRIBLOCATIONPROC) (GLuint program, const char* name);
typedef void   (APIENTRY* PFNGLGETPROGRAMINFOLOGPROC) (GLuint program, GLsizei bufSize, GLsizei* length, char* infoLog);
typedef void   (APIENTRY* PFNGLGETPROGRAMIVPROC) (GLuint program, GLenum pname, GLint* params);
typedef void   (APIENTRY* PFNGLGETSHADERINFOLOGPROC) (GLuint shader, GLsizei bufSize, GLsizei* length, char* infoLog);
typedef void   (APIENTRY* PFNGLGETSHADERIVPROC) (GLuint shader, GLenum pname, GLint* params);
typedef void   (APIENTRY* PFNGLLINKPROGRAMPROC) (GLuint program);
typedef void   (APIENTRY* PFNGLSHADERSOURCEPROC) (GLuint shader, GLsizei count, const char** string, const GLint* length);
typedef void   (APIENTRY* PFNGLUSEPROGRAMPROC) (GLuint program);
typedef void   (APIENTRY* PFNGLVERTEXATTRIBPOINTERPROC) (GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const GLvoid* pointer);
typedef void   (APIENTRY* PFNGLBINDATTRIBLOCATIONPROC) (GLuint program, GLuint index, const char* name);
typedef GLint  (APIENTRY* PFNGLGETUNIFORMLOCATIONPROC) (GLuint program, const char* name);
typedef void   (APIENTRY* PFNGLUNIFORMMATRIX4FVPROC) (GLint location, GLsizei count, GLboolean transpose, const GLfloat* value);
typedef void   (APIENTRY* PFNGLACTIVETEXTUREPROC) (GLenum texture);
typedef void   (APIENTRY* PFNGLUNIFORM1IPROC) (GLint location, GLint v0);
typedef void   (APIENTRY* PFNGLGENERATEMIPMAPPROC) (GLenum target);
typedef void   (APIENTRY* PFNGLDISABLEVERTEXATTRIBARRAYPROC) (GLuint index);
typedef void   (APIENTRY* PFNGLUNIFORM3FVPROC) (GLint location, GLsizei count, const GLfloat* value);
typedef void   (APIENTRY* PFNGLUNIFORM4FVPROC) (GLint location, GLsizei count, const GLfloat* value);
typedef void   (APIENTRY* PFNGLBUFFERSUBDATAPROC)  (GLenum target, ptrdiff_t offset, ptrdiff_t size, const void * data);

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
PFNGLUNIFORM3FVPROC glUniform3fv;
PFNGLUNIFORM4FVPROC glUniform4fv;
PFNGLBUFFERSUBDATAPROC glBufferSubData;


#ifdef _WINDOWS
#ifndef APIENTRY
#define APIENTRY __stdcall
#endif

constexpr int WGL_DRAW_TO_WINDOW_ARB		  =  0x2001;
constexpr int WGL_ACCELERATION_ARB			  =  0x2003;
constexpr int WGL_SWAP_METHOD_ARB			  =  0x2007;
constexpr int WGL_SUPPORT_OPENGL_ARB		  =  0x2010;
constexpr int WGL_DOUBLE_BUFFER_ARB			  =  0x2011;
constexpr int WGL_PIXEL_TYPE_ARB			  =  0x2013;
constexpr int WGL_COLOR_BITS_ARB			  =  0x2014;
constexpr int WGL_DEPTH_BITS_ARB			  =  0x2022;
constexpr int WGL_STENCIL_BITS_ARB			  =  0x2023;
constexpr int WGL_FULL_ACCELERATION_ARB		  =  0x2027;
constexpr int WGL_SWAP_EXCHANGE_ARB			  =  0x2028;
constexpr int WGL_TYPE_RGBA_ARB				  =  0x202B;
constexpr int WGL_CONTEXT_MAJOR_VERSION_ARB	  =  0x2091;
constexpr int WGL_CONTEXT_MINOR_VERSION_ARB	  =  0x2092;


typedef BOOL(WINAPI* PFNWGLCHOOSEPIXELFORMATARBPROC) (HDC hdc, const int* piAttribIList, const FLOAT* pfAttribFList, UINT nMaxFormats, int* piFormats, UINT* nNumFormats);
typedef HGLRC(WINAPI* PFNWGLCREATECONTEXTATTRIBSARBPROC) (HDC hDC, HGLRC hShareContext, const int* attribList);
typedef BOOL(WINAPI* PFNWGLSWAPINTERVALEXTPROC) (int interval);

PFNWGLCHOOSEPIXELFORMATARBPROC wglChoosePixelFormatARB;
PFNWGLCREATECONTEXTATTRIBSARBPROC wglCreateContextAttribsARB;
PFNWGLSWAPINTERVALEXTPROC wglSwapIntervalEXT;

#ifndef dbglog
#define dbglog(MSG)
#define gl_header_dbglog
#endif

#define LOAD_GL_EXTENSION(type, fn) fn = (type)wglGetProcAddress(#fn); do {if (fn == nullptr) {dbglog(#fn << " was not found"); return false;}}while(0); 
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
                              0,0,
                              640,480,
                              0,0, instance, 0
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

#ifdef gl_header_dbglog
#undef dbglog 
#endif

#endif //_WINDOWS

#endif //_G_L_LOADER_H
