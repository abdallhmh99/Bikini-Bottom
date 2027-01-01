#include "Harbor.h"
#include <exception>

static Launch launch;
static int view = 1;
static float timeInWater = 0;
void showTestScene(int view, int width, int height, const Launch& launch, float time);

LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM key, LPARAM data) {
    if (message == WM_KEYDOWN) {
        if (data & (1L<<30)) return 0;
        if (key == VK_ESCAPE) PostQuitMessage(0);
        if (key >= '1' && key <= '4') view = int(key-'0');
        if (key == 'R') launch = Launch{};
        if ((key == 'F' || key == VK_SPACE) && !launch.flying) {
            launch.start();
            view = 2;
        }
        return 0;
    }
    if (message == WM_CLOSE) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window,message,key,data);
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
    wc.lpszClassName = L"HarborTest";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&wc);

    int w = std::min(1280, GetSystemMetrics(SM_CXSCREEN) - 64);
    int h = std::min(w * 9 / 16, GetSystemMetrics(SM_CYSCREEN) - 110);
    RECT size = {0, 0, h * 16 / 9, h};
    AdjustWindowRect(&size, WS_OVERLAPPEDWINDOW, FALSE);
    HWND window = CreateWindowW(wc.lpszClassName,
        L"Harbor   |   1 Parking   2 Rocket   3 Trench   4 Button   F / Space Launch   R Reset   Esc Exit",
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
        loadHarbor();
    } catch (const std::exception& error) {
        MessageBoxA(window, error.what(), "Cannot load scene", MB_ICONERROR);
        return 1;
    }
    ShowWindow(window, show);
    SetTimer(window, 1, 16, nullptr);
    ULONGLONG last = GetTickCount64();
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_TIMER && !IsIconic(window)) {
            ULONGLONG now = GetTickCount64();
            float dt = std::min(0.1f, (now - last) / 1000.0f);
            launch.update(dt);
            timeInWater += dt;
            last = now;
            RECT area;
            GetClientRect(window, &area);
            showTestScene(view, area.right, area.bottom, launch, timeInWater);
            SwapBuffers(dc);
        }
        DispatchMessageW(&msg);
    }
    wglMakeCurrent(nullptr, nullptr);
    wglDeleteContext(context);
    ReleaseDC(window, dc);
    DestroyWindow(window);
    return 0;
}
