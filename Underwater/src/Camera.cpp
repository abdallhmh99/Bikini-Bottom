#include "World.h"
#include "Park.h"
#include "Harbor.h"
#include "Restaurant.h"

static bool blocked(float x, float y, float z) {
    return blockedByNeighborhood(x,y,z) || blockedByPark(x,y,z) ||
           blockedByHarbor(x,y,z) || blockedByRestaurant(x,y,z);
}

void Camera::turn(float horizontal, float vertical) {
    yaw += horizontal;
    pitch = std::clamp(pitch + vertical, -82.0f, orbit ? -12.0f : 82.0f);
}

void Camera::move(float forward, float side, float up) {
    float angle = yaw * pi / 180;
    if (orbit) {
        // ننظر إلى نقطة ثابتة في الوسط وندور حولها.
        radius = std::clamp(radius - forward, 10.0f, 60.0f);
        float distance = radius * cosf(pitch * pi / 180);
        x = -distance * sinf(angle);
        z =  distance * cosf(angle);
        y = -radius * sinf(pitch * pi / 180);
        // نرفع كاميرا الدوران فوق المباني والألعاب.
        float clearance = inPark(x,z) ? 11 : (inNeighborhood(x,z) ? 10 : 0);
        if (inHarbor(x,z)) clearance = 3;
        if (inRestaurant(x,z)) clearance = 11.5f;
        if (y < clearance) {
            y = clearance;
            pitch = -atan2f(y, distance) * 180 / pi;
            radius = sqrtf(y*y + distance*distance);
        }
        return;
    }

    // خطوات قصيرة حتى لا تتجاوز الكاميرا بابًا رقيقًا عند الحركة السريعة.
    float dx = forward * sinf(angle) + side * cosf(angle);
    float dz = -forward * cosf(angle) + side * sinf(angle);
    int steps = std::max(1, int(ceilf((fabsf(dx)+fabsf(dz)+fabsf(up))/0.18f)));
    for (int i = 0; i < steps; ++i) {
        float nx = std::clamp(x + dx/steps, -65.0f, 65.0f);
        float nz = std::clamp(z + dz/steps, -65.0f, 65.0f);
        if (dx && floorHeight(nx,z) < y-0.35f && !blocked(nx,y,z)) x = nx;
        if (dz && floorHeight(x,nz) < y-0.35f && !blocked(x,y,nz)) z = nz;
        float ny = std::clamp(y + up/steps, floorHeight(x,z) + 0.8f, 26.0f);
        if (ny != y && !blocked(x,ny,z)) y = ny;
    }
}

void Camera::apply() const {
    float a = yaw * pi / 180;
    float b = pitch * pi / 180;
    gluLookAt(x, y, z,
              x + sinf(a) * cosf(b), y + sinf(b), z - cosf(a) * cosf(b),
              0, 1, 0);
}
