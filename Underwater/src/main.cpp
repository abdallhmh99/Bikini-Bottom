#include "World.h"
#include "Audio.h"
#include "Park.h"
#include "Harbor.h"
#include "BoatCar.h"
#include "Submarine.h"
#include "Restaurant.h"
#include <stdexcept>
#include <windowsx.h>
#include <exception>

Camera camera;
bool keys[256] = {};
float timeInWater = 0;

static void walk(float dt) {
    float speed = (keys[VK_SHIFT] ? 16 : 7) * dt;
    if (!camera.orbit && !keys[VK_SHIFT] && camera.y < 4 &&
        (inNeighborhood(camera.x,camera.z) || inPark(camera.x,camera.z) ||
         inHarbor(camera.x,camera.z) || inRestaurant(camera.x,camera.z))) speed = 3 * dt;
    float side = (keys['D'] - keys['A']) * speed;
    float up = (keys['E'] - keys['Q']) * speed;
    if (side || up || keys['W'] || keys['S'] || keys[VK_LEFT] || keys[VK_RIGHT] || keys[VK_UP] || keys[VK_DOWN])
        stopTracking();
    camera.turn((keys[VK_RIGHT] - keys[VK_LEFT]) * 65 * dt,
                (keys[VK_UP] - keys[VK_DOWN]) * 65 * dt);
    if (camera.orbit) camera.turn(side * 5, -up * 4);
    camera.move((keys['W'] - keys['S']) * speed, side, up);
}

void update(float dt) {
    if (sub.aboard) sub.drive(camera,keys,dt);
    else if (driver>=0) drive(camera,keys,dt);
    else walk(dt);
    updateDoors(dt, camera);
    restaurant.update(dt,camera.x,camera.z-restaurantZ);
    updatePark(dt);
    updateHarbor(camera,dt);
    updateAudio(camera,dt);
    timeInWater += dt;
}

// للمفتاحين F و L وظيفة مختلفة حسب المنطقة التي يقف فيها الزائر.
static void interactNearby(int key) {
    if (inRestaurant(camera.x,camera.z) && camera.y < 3) {
        if (key == 'F') restaurant.interact(camera.x,camera.z-restaurantZ);
        else restaurant.light = !restaurant.light;
    } else if (key == 'F' && inHarbor(camera.x,camera.z)) {
        tryLaunch(camera);
    } else if (inPark(camera.x,camera.z)) {
        parkControl(camera,key);
    } else {
        interact(camera,key);
    }
}

static void selectView(int key) {
    if (key=='U') {sub.approach(camera); return;}
    if (key=='P') {findCar(camera); return;}
    if (key=='M' || key=='N') {
        stopTracking();
        camera = Camera{};
        camera.x = key=='M'?0:13;
        camera.y = key=='M'?1.68f:9;
        camera.z = restaurantZ + (key=='M'?6.84f:21);
        camera.yaw = key=='M'?0:-33;
        camera.pitch = key=='M'?0:-13;
    }
    if ((key >= '0' && key <= '9') || key == 'R') stopTracking();
    if (key == 'H' || key == 'B' || key == 'T') harborView(camera,key);
    if (key >= '5' && key <= '8') neighborhoodView(camera,key);
    if (key == '9' || key == '0') parkView(camera,key);
    if (key == '1' || key == 'R') {
        // منظر المدينة من جهة المرفأ. يبقى الحي يسارًا وموقع المطعم في الوسط.
        camera = Camera{};
        camera.x = -12;
        camera.y = 18;
        camera.z = 62;
        camera.yaw = 9;
        camera.pitch = -17;
    }
    if (key == '2') {
        camera = Camera{};
        camera.orbit = true;
        camera.move(0, 0, 0);
    }
    // مكانان آمنان فوق منتصف الخندقين لتجربة الغوص بالمفتاح Q.
    if (key == '3' || key == '4') {
        camera = Camera{};
        camera.y = 3;
        camera.x = key == '3' ? 0 : 40;
        camera.z = key == '3' ? trenchCenter(camera.x) : farTrench(camera.x);
        camera.yaw = key == '3' ? 70 : 146;
        camera.pitch = -21;
    }
}

// ننفّذ هذه الأوامر مرة لكل ضغطة. تستمر الحركة في update طالما المفتاح مضغوط.
static void handleKeyPress(int key) {
    if (key == 'K') toggleAudio();
    else if (key == 'G') boardVehicle(camera);
    else if (driver >= 0 || sub.aboard) return;
    else if (key == 'F' || key == 'L') interactNearby(key);
    else selectView(key);
}

LRESULT CALLBACK windowProc(HWND window, UINT message, WPARAM key, LPARAM data) {
    static int lastX, lastY;
    int x = GET_X_LPARAM(data), y = GET_Y_LPARAM(data);
    switch (message) {
    case WM_KEYDOWN:
        if (key == VK_ESCAPE) PostQuitMessage(0);
        if (key < 256 && !keys[key]) handleKeyPress(int(key));
        if (key < 256) keys[key] = true;
        return 0;
    case WM_KEYUP:
        if (key < 256) keys[key] = false;
        return 0;
    case WM_KILLFOCUS:
        for (bool& down : keys) down = false;
        return 0;
    case WM_LBUTTONDOWN:
        SetCapture(window);
        lastX = x;
        lastY = y;
        return 0;
    case WM_MOUSEMOVE:
        if (GetCapture() == window) {
            stopTracking();
            camera.turn((x - lastX) * 0.22f, (lastY - y) * 0.22f);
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
        loadNeighborhood();
        loadPark();
        loadHarbor();
        if (!loadSigns(dc)) throw std::runtime_error("Cannot load restaurant signs");
    } catch (const std::exception& error) {
        MessageBoxA(window, error.what(), "Cannot load scene", MB_ICONERROR);
        return 1;
    }
    selectView('1');
    ShowWindow(window, show);
    startAudio(window);
    SetTimer(window, 1, 16, nullptr);
    ULONGLONG last = GetTickCount64();
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (msg.message == WM_TIMER && !IsIconic(window)) {
            ULONGLONG now = GetTickCount64();
            update(std::min(0.05f, (now - last) / 1000.0f));
            last = now;
            RECT area;
            GetClientRect(window, &area);
            drawScene(camera, area.right, area.bottom, timeInWater);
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
