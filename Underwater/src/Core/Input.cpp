#include "Core/Input.h"
#include "Core/Config.h"
#include "Common/Audio.h"
#include "Environment/Terrain.h"
#include "Neighborhood/Neighborhood.h"
#include "AmusementPark/Park.h"
#include "Harbor/Harbor.h"
#include "Vehicles/BoatCar.h"
#include "Vehicles/Submarine.h"
#include "Restaurant/Restaurant.h"

static bool keys[256] = {};

static void walk(Camera& camera, float dt) {
    // نمشي ببطء قرب المداخل حتى يسهل الوقوف عند الباب.
    float speed = 7;
    if (keys[VK_SHIFT]) speed = 16;
    else if (!camera.orbit && camera.y < 4 &&
        (inNeighborhood(camera.x,camera.z) || inPark(camera.x,camera.z) ||
         inHarbor(camera.x,camera.z) || inRestaurant(camera.x,camera.z))) speed = 3;
    float step = speed * dt;
    float side = (keys['D'] - keys['A']) * step;
    float up = (keys['E'] - keys['Q']) * step;
    if (side || up || keys['W'] || keys['S'] || keys[VK_LEFT] || keys[VK_RIGHT] || keys[VK_UP] || keys[VK_DOWN])
        stopTracking();
    camera.turn((keys[VK_RIGHT] - keys[VK_LEFT]) * TURN_SPEED * dt,
                (keys[VK_UP] - keys[VK_DOWN]) * TURN_SPEED * dt);
    if (camera.orbit) camera.turn(side * 5, -up * 4);
    camera.move((keys['W'] - keys['S']) * step, side, up);
}

void updateMovement(Camera& camera, float dt) {
    if (sub.aboard) sub.drive(camera,keys,dt);
    else if (driver>=0) drive(camera,keys,dt);
    else walk(camera,dt);
}

// للمفتاحين F و L وظيفة مختلفة حسب المنطقة التي يقف فيها الزائر.
static void interactNearby(Camera& camera, int key) {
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

void selectView(Camera& camera, int key) {
    if (key=='U') {sub.approach(camera); return;}
    if (key=='P') {findCar(camera); return;}
    if (key=='M' || key=='N') {
        stopTracking();
        restaurantView(camera,key);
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

// نتجاهل تكرار الرسالة أثناء الضغط. تقرأ الحركة حالة المفتاح في كل إطار.
void keyDown(Camera& camera, int key) {
    if (key < 0 || key >= 256 || keys[key]) return;
    keys[key] = true;
    if (key == 'K') toggleAudio();
    else if (key == 'G') boardVehicle(camera);
    else if (driver >= 0 || sub.aboard) return;
    else if (key == 'F' || key == 'L') interactNearby(camera,key);
    else selectView(camera,key);
}

void keyUp(int key) {
    if (key >= 0 && key < 256) keys[key] = false;
}

// لا تستمر الحركة عند الانتقال إلى نافذة أخرى.
void releaseKeys() {
    for (bool& down : keys) down = false;
}

void dragView(Camera& camera, int dx, int dy) {
    stopTracking();
    camera.turn(dx * 0.22f, -dy * 0.22f);
}
