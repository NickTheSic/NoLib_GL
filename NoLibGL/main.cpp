#define WINDOWS_32_MEAN_AND_LEAN
#include <Windows.h>

#include "metGL.h"
#include "windows_platform_init.h"
#include "DebugLog.h"

#include "Game.h"

bool isRunning = true;

LRESULT CALLBACK 
WindowProc(HWND window, UINT msg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = 0;

    //MyGame* game = (MyGame*)GetWindowLongPtr(window, GWLP_USERDATA);

    switch (msg)
    {
    case WM_CREATE:
    {
        LPCREATESTRUCT pcs = (LPCREATESTRUCT)lParam;
        //MyGame* game = (MyGame*)pcs->lpCreateParams;
        //sSetWindowLongPtr(window, GWLP_USERDATA, (LONG_PTR)(game));
        result = 1;
    } break;

    case WM_KEYDOWN:
    {
        switch ((unsigned int)wParam)
        {
        case VK_ESCAPE:
        {
            isRunning = false;
        } break;
        }
    } break;

    case WM_KEYUP:
    {

    } break;

    case WM_SIZE:
    {
        const int w = LOWORD(lParam);
        const int h = HIWORD(lParam);

        glViewport(0, 0, LOWORD(lParam), HIWORD(lParam));
    } break;

    case WM_LBUTTONDOWN:
    {
        const int x = LOWORD(lParam);
        const int y = HIWORD(lParam);
    } break;

    case WM_DESTROY:
    case WM_CLOSE:
    {
        isRunning = false;
    } break;

    default:
    {
        result = DefWindowProc(window, msg, wParam, lParam);
    } break;
    }

    return result;
}

struct Platform
{
    HWND window = NULL;
    HDC device = {};
    HGLRC context = {};
};

int main()
{
    Platform platform = {};

    if (!LoadGLExtensions())
    {
        return GetLastError();
    }

    if (!platform_create_window(platform.window, 800, 600, TEXT("NoLibGL"), WindowProc, nullptr))
    {
        return GetLastError();
    }

    if (!init_opengl(platform.window, platform.device, platform.context))
    {
        return GetLastError();
    }

    glClearColor(0.3f, 0.5f, 0.9f, 1.0f);

    InitGame();

    while (isRunning)
    {
        MSG msg = {};
        while (PeekMessage(&msg, platform.window, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        UpdateGame();
        RenderGame();

        SwapBuffers(platform.device);
    }

    // clean up
    wglMakeCurrent(0, 0);
    wglDeleteContext(platform.context);
    ReleaseDC(platform.window, platform.device);
    DestroyWindow(platform.window);

	return 0;
}