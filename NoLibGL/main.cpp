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

#include <sstream>

float fpsTime = 0.0f;
int frameCount = 0;

void ShowFPS(HWND window, Game* game, float delta)
{
    fpsTime += delta;
    if (fpsTime > 1)
    {
        double fps = double(frameCount) / fpsTime;
        double msPerFrame = 1000.0 / fps;

        std::ostringstream ostream;
        ostream.precision(2);
        ostream << std::fixed <<
            "NoLibGL " <<
            "FPS: " << fps <<
            " Frame Time: " << msPerFrame << "ms";

        SetWindowTextA(window, ostream.str().c_str());

        fpsTime = 0.0f;
        frameCount = 0;
    }
    frameCount++;
}

bool isRunning = true;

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
        Game* game = (Game*)pcs->lpCreateParams;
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

        GLint worldSizeLoc = glGetUniformLocation(game->batch.shader.program, "u_WorldSize");
        if (worldSizeLoc != GL_INVALID_VALUE)
        { 
            float size[2] = {w, h};
            glUniform2fv(worldSizeLoc, 1, size);
        }

        glViewport(0, 0, LOWORD(lParam), HIWORD(lParam));
        game->size.x = w;
        game->size.y = h;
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

    init_timer(timer);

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

    free_game(game);
    delete game;
    // clean up
    wglMakeCurrent(0, 0);
    wglDeleteContext(platform.context);
    ReleaseDC(platform.window, platform.device);
    DestroyWindow(platform.window);

	return 0;
}