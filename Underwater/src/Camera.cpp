#include "World.h"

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
        return;
    }

    float nextX = x + forward * sinf(angle) + side * cosf(angle);
    float nextZ = z - forward * cosf(angle) + side * sinf(angle);
    nextX = std::clamp(nextX, -65.0f, 65.0f);
    nextZ = std::clamp(nextZ, -65.0f, 65.0f);
    // تمنع الجدران الحادة الخروج من الخندق قبل الصعود.
    if (floorHeight(nextX, nextZ) < y - 0.35f) {
        x = nextX;
        z = nextZ;
    }
    y = std::clamp(y + up, floorHeight(x, z) + 0.8f, 26.0f);
}

void Camera::apply() const {
    float a = yaw * pi / 180;
    float b = pitch * pi / 180;
    gluLookAt(x, y, z,
              x + sinf(a) * cosf(b), y + sinf(b), z - cosf(a) * cosf(b),
              0, 1, 0);
}
