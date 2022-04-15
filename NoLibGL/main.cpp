#define WINDOWS_32_MEAN_AND_LEAN
#include <Windows.h>

#include "metGL.h"
#include "windows_platform_init.h"
#include "Debug.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "RenderBatch.h"
#include "Game.h"
#include "Timer.h"

global_variable bool isRunning = true;

LRESULT CALLBACK 
WindowProc(HWND window, UINT msg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = 0;

    Game* game = (Game*)GetWindowLongPtr(window, GWLP_USERDATA);

    switch (msg)
    {
    case WM_CREATE:
    {
        LPCREATESTRUCT pcs = (LPCREATESTRUCT)lParam;
        game = (Game*)pcs->lpCreateParams;
        ::SetWindowLongPtr(window, GWLP_USERDATA, (LONG_PTR)(game));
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

        glViewport(0, 0, w, h);
        game->size.x = w;
        game->size.y = h;

        GLint worldSizeLoc = glGetUniformLocation(game->batch.shader.program, "u_WorldSize");
        if (worldSizeLoc != -1)
        {
            glUniform2fv(worldSizeLoc, 1, &game->size.x);
        }
    } break;

    case WM_LBUTTONDOWN:
    {
        const int x = LOWORD(lParam);
        const int y = HIWORD(lParam);
    } break;

    case WM_MOUSEMOVE:
    {
        const int x = LOWORD(lParam);
        const int y = HIWORD(lParam);

        add_render_position(game, x, game->size.y - y);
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
    HDC device = NULL;
    HGLRC context = NULL;
};

int main()
{
    Platform platform = {};
    Game* game = new Game();
    Timer timer;

    if (!LoadGLExtensions())
    {
        return GetLastError();
    }

    if (!platform_create_window(platform.window, 800, 600, TEXT("NoLibGL"), WindowProc, game))
    {
        return GetLastError();
    }

    if (!init_opengl(platform.window, platform.device, platform.context))
    {
        return GetLastError();
    }

    glClearColor(0.3f, 0.5f, 0.9f, 1.0f);

    InitGameStub(game, platform.window);

    while (isRunning)
    {
        MSG msg = {};
        while (PeekMessage(&msg, platform.window, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        update_timer(timer);
        UpdateGameStub(game, timer.delta);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        RenderGameStub(game);
        SwapBuffers(platform.device);

        ShowFPS(platform.window, game, timer.delta);
    }

    // clean up
    free_game(game);
    delete game;

    wglMakeCurrent(0, 0);
    wglDeleteContext(platform.context);
    ReleaseDC(platform.window, platform.device);
    DestroyWindow(platform.window);

	return 0;
}