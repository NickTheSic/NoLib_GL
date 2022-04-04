#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <iostream>
#define dbglog(msg); std::cout << msg << std::endl
#define dbgval(val); std::cout << #val << ": " << val << std::endl;

#include "GLLoader.h"
#include "Renderer.h"
#include "Shader.h"
#include "BatchRenderer.h"

bool isRunning = true;

struct MyGame
{
    float w, h;
    RenderBatch batch;
    std::vector<Mesh> meshes;
};

void add_quad_to_batch(MyGame* game, float _x, float _y)
{
    float x = _x/(game->w/2)-1;
    float y = _y/(game->h/2)-1;
    
    //indice offset
    unsigned int io = game->batch.vertices.size()/2;
    game->batch.vertices.insert(game->batch.vertices.end(), {
                                    x - 0.1f, y - 0.1f,
                                    x + 0.1f, y - 0.1f,
                                    x + 0.1f, y + 0.1f,
                                    x - 0.1f, y + 0.1f
                                });
    
    game->batch.indices.insert(game->batch.indices.end(), {0 + io,1 + io,2 + io,2 + io,3 + io,0 + io});
    
    glBindVertexArray(game->batch.vao);
    glBindBuffer(GL_ARRAY_BUFFER, game->batch.vbo);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(float) * game->batch.vertices.size(), game->batch.vertices.data());
    
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, game->batch.ebo);
    glBufferSubData(GL_ELEMENT_ARRAY_BUFFER, 0, sizeof(unsigned int) * game->batch.indices.size(), game->batch.indices.data());
}

void add_mesh_to_game(MyGame* game, float _x, float _y)
{
    float x = _x/(game->w/2)-1;
    float y = _y/(game->h/2)-1;
    
    game->meshes.push_back({});
    
    Mesh& m = game->meshes.at(game->meshes.size()-1);
    
    m.vertices = {
        x-0.1f, y-0.1f,
        x+0.1f, y-0.1f,
        x+0.1f, y+0.1f,
        x-0.1f, y+0.1f
    };
    
    m.indices = {
        0,1,2,2,3,0
    };
    
    init_mesh(m);
}

LRESULT CALLBACK WindowProc(HWND window, UINT msg, WPARAM wParam, LPARAM lParam)
{
    LRESULT result = 0;
    
    MyGame *game = (MyGame*)GetWindowLongPtr(window, GWLP_USERDATA);
    
    switch (msg)
    {
        case WM_CREATE:
        {
            LPCREATESTRUCT pcs = (LPCREATESTRUCT)lParam;
            MyGame *game = (MyGame *)pcs->lpCreateParams;
            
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
            //wParam is type of request
            
            //width = LOWORD(lParam);
            //height = HIWORD(lParam);
            glViewport(0,0,LOWORD(lParam), HIWORD(lParam));
            game->w = LOWORD(lParam);
            game->h = HIWORD(lParam);
        } break;
        
        case WM_LBUTTONDOWN:
        {
            const int x = LOWORD(lParam);
            const int y = HIWORD(lParam);
            add_quad_to_batch(game, x, game->h-y);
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
    HWND  window;
    HDC   device;
    HGLRC context;
};

int main()
{
    if (!LoadGLExtensions())
    {
        dbglog("Failed to load extensions");
        return GetLastError();
    }
    
    Platform platform = {};
    MyGame Game = {};
    
    // create our window
    {
        HINSTANCE instance = GetModuleHandle(0);
        
        WNDCLASSEX wc = {};
        wc.cbSize = sizeof(WNDCLASSEX);
        wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
        wc.hInstance = instance;
        wc.lpszClassName = TEXT("GLNoLib");
        wc.lpfnWndProc = WindowProc;
        wc.hCursor = LoadCursor(instance, IDC_ARROW);
        wc.hIcon = LoadIcon(instance, IDI_WINLOGO);
        
        if (!RegisterClassEx(&wc))
        {
            dbglog("Failed to register class");
            return GetLastError();
        }
        
        int h = 600;
        int w = 800;
        int x = (GetSystemMetrics(SM_CXSCREEN) - w) / 2;
        int y = (GetSystemMetrics(SM_CYSCREEN) - h) / 2;
        
        platform.window = CreateWindowEx(WS_EX_APPWINDOW,
                                         wc.lpszClassName,
                                         TEXT("Noglib"),
                                         WS_SYSMENU | WS_MINIMIZEBOX | WS_THICKFRAME | WS_BORDER,
                                         x, y, w, h,
                                         0, 0, instance, &Game /*Can be my game data*/);
        
        if (platform.window == 0)
        {
            dbglog("Failed to create window");
            return GetLastError();
        }
    }
    
    // initialize opengl
    {
        platform.device = GetDC(platform.window);
        if (platform.device == 0)
        {
            dbglog("Failed to create device");
            return GetLastError();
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
            
            if (!wglChoosePixelFormatARB(platform.device, attributeListInt, NULL, 1, &pixelFormat, &formatCount))
            {
                dbglog("Unable to choose pixel format");
                return GetLastError();
            }
            
            // If the video card/display can handle our desired pixel format then we set it as the current one.
            PIXELFORMATDESCRIPTOR pixelFormatDescriptor = {};
            if (!SetPixelFormat(platform.device, pixelFormat, &pixelFormatDescriptor))
            {
                dbglog("Unable to set pixel format");
                return GetLastError();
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
            
            platform.context = wglCreateContextAttribsARB(platform.device, 0, attributeList);
            if (platform.context == NULL)
            {
                dbglog("Renderer context was null");
                return GetLastError();
            }
        }
        
        if (!wglMakeCurrent(platform.device, platform.context))
        {
            dbglog("Failed to make context current");
            return GetLastError();
        }
        
        // Set the depth buffer to be entirely cleared to 1.0 values.
        glClearDepth(1.0f);
        // Enable depth testing.
        glEnable(GL_DEPTH_TEST);
        // Set the polygon winding to front facing for the left handed system.
        //glFrontFace(GL_CCW);
        // Enable back face culling.
        //glEnable(GL_CULL_FACE);
        //glCullFace(GL_BACK);
        
        // @todo: set up matrices? 
        
        // Get the name of the video card.
        {
            char* rendererString;
            rendererString = (char*)glGetString(GL_RENDERER);
            if (rendererString) dbglog(rendererString);
        }
        
        //vsync
        wglSwapIntervalEXT(0);
    }
    
    {
        ShowWindow(platform.window, SW_SHOW);
        SetForegroundWindow(platform.window);
        SetFocus(platform.window);
        
        glClearColor(0.3,0.5,0.9,1.0);
        //glViewport(0, 0, 800, 600);
    }
    
    init_simple_shader();
    
    //Mesh quad;
    //quad.vertices = {-0.5f, -0.5f,0.5f, -0.5f,0.5f, 0.5f,-0.5f, 0.5f};
    //quad.indices = {2,3,0,0,1,2};
    //init_mesh(quad);
    
    init_render_batch(Game.batch);
    
    //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    
    while (isRunning)
    {
        MSG msg = {};
        while (PeekMessage(&msg, platform.window, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        
        // keep track of how much memory I am using
        {
            //MEMORYSTATUSEX status = {};
            //status.dwLength = sizeof(status);
            //GlobalMemoryStatusEx(&status);
        }
        
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
        //render
        
        //for (auto& m : Game.meshes){
        //render_mesh(m);}
        render_batch(Game.batch);
        
        SwapBuffers(platform.device);
    }
    
    
    //clean up
    wglMakeCurrent(0,0);
    wglDeleteContext(platform.context);
    ReleaseDC(platform.window, platform.device);
    DestroyWindow(platform.window);
    
    return 0;
}
