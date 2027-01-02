#include "Core/Input.h"
#include "Core/Scene.h"
#include "Common/Audio.h"
#include <windowsx.h>
#include <exception>

static Camera camera;

LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM key, LPARAM data) {
    static int lastX, lastY;
    int x = GET_X_LPARAM(data), y = GET_Y_LPARAM(data);
    switch (message) {
    case WM_KEYDOWN:
        if (key == VK_ESCAPE) PostQuitMessage(0);
        else keyDown(camera,int(key));
        return 0;
    case WM_KEYUP:
        keyUp(int(key));
        return 0;
    case WM_KILLFOCUS:
        releaseKeys();
        return 0;
    case WM_LBUTTONDOWN:
        SetCapture(window);
        lastX = x;
        lastY = y;
        return 0;
    case WM_MOUSEMOVE:
        if (GetCapture() == window) {
            dragView(camera,x-lastX,y-lastY);
            lastX = x;
            lastY = y;
        }
        return 0;
    case WM_LBUTTONUP:
        ReleaseCapture();
        return 0;
    case WM_CLOSE:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, key, data);
}

// إعداد نافذة Windows وسياق OpenGL مرة واحدة فقط.
HGLRC startOpenGL(HDC dc) {
    PIXELFORMATDESCRIPTOR format = {};
    format.nSize = sizeof(format);
    format.nVersion = 1;
    format.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    format.iPixelType = PFD_TYPE_RGBA;
    format.cColorBits = 24;
    format.cDepthBits = 24;
    format.cStencilBits = 8;
    int id = ChoosePixelFormat(dc, &format);
    if (!id || !SetPixelFormat(dc, id, &format)) return nullptr;
    HGLRC context = wglCreateContext(dc);
    if (!context || !wglMakeCurrent(dc, context)) {
        if (context) wglDeleteContext(context);
        return nullptr;
    }
    return context;
}

int WINAPI WinMain(HINSTANCE app, HINSTANCE, LPSTR, int show) {
    SetProcessDPIAware();
    WNDCLASSW wc = {};
    wc.style = CS_OWNDC;
    wc.hInstance = app;
    wc.lpfnWndProc = windowProc;
    wc.lpszClassName = L"SeaFloor";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&wc);

    int w = std::min(1280, GetSystemMetrics(SM_CXSCREEN) - 64);
    int h = std::min(w * 9 / 16, GetSystemMetrics(SM_CYSCREEN) - 110);
    RECT size = {0, 0, h * 16 / 9, h};
    AdjustWindowRect(&size, WS_OVERLAPPEDWINDOW, FALSE);
    HWND window = CreateWindowW(wc.lpszClassName,
        L"Sea Floor | 1 City  2 Orbit  3/4 Trenches  5-8 Homes  9/0 Park  N/M Diner  H Marina  B/T Rocket  P Boat  U Sub  G Enter/Exit  WASD Drive  E/Q Up/Down",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
        size.right - size.left, size.bottom - size.top, nullptr, nullptr, app, nullptr);
    if (!window) return 1;
    HDC dc = GetDC(window);
    HGLRC context = startOpenGL(dc);
    if (!context) {
        MessageBoxW(window, L"Could not start OpenGL.", L"Sea Floor", MB_ICONERROR);
        return 1;
    }
    try {
        loadScene(dc,camera);
    } catch (const std::exception& error) {
        MessageBoxA(window, error.what(), "Cannot load scene", MB_ICONERROR);
        return 1;
    }
    ShowWindow(window, show);
    startAudio(window);
    SetTimer(window, 1, 16, nullptr);
    ULONGLONG last = GetTickCount64();
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_TIMER && !IsIconic(window)) {
            ULONGLONG now = GetTickCount64();
            updateScene(camera,std::min(0.05f, (now - last) / 1000.0f));
            last = now;
            RECT area;
            GetClientRect(window, &area);
            drawScene(camera, area.right, area.bottom);
            SwapBuffers(dc);
        }
        DispatchMessageW(&msg);
    }
    stopAudio();
    wglMakeCurrent(nullptr, nullptr);
    wglDeleteContext(context);
    ReleaseDC(window, dc);
    DestroyWindow(window);
    return 0;
}
