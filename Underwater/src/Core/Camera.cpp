#include "Common/Collision.h"
#include "Environment/Terrain.h"
#include "Core/Config.h"
#include "Core/Camera.h"

void Camera::turn(float horizontal, float vertical) {
    yaw += horizontal;
    pitch = std::clamp(pitch + vertical, -82.0f, orbit ? -12.0f : 82.0f);
}

// نحسب موقع العين على دائرة حول مركز المدينة.
void Camera::moveInOrbit(float angle, float forward) {
    // ننظر إلى نقطة ثابتة في الوسط وندور حولها.
    radius = std::clamp(radius - forward, 10.0f, 60.0f);
    float distance = radius * cosf(pitch * pi / 180);
    x = -distance * sinf(angle);
    z =  distance * cosf(angle);
    y = -radius * sinf(pitch * pi / 180);
    // نرفع كاميرا الدوران فوق المباني والألعاب.
    float clearance = orbitClearance(x,z);
    if (y < clearance) {
        y = clearance;
        pitch = -atan2f(y, distance) * 180 / pi;
        radius = sqrtf(y*y + distance*distance);
    }
}

void Camera::move(float forward, float side, float up) {
    // الدوال المثلثية تستقبل الزاوية بالراديان.
    float angle = yaw * pi / 180;
    if (orbit) {
        moveInOrbit(angle,forward);
        return;
    }

    // خطوات قصيرة حتى لا تتجاوز الكاميرا بابًا رقيقًا عند الحركة السريعة.
    float dx = forward * sinf(angle) + side * cosf(angle);
    float dz = -forward * cosf(angle) + side * sinf(angle);
    float travel = fabsf(dx) + fabsf(dz) + fabsf(up);
    int steps = std::max(1, int(ceilf(travel / MOVE_SUBSTEP)));
    // نفحص كل محور وحده ليسمح الجدار بالحركة الموازية له.
    for (int i = 0; i < steps; ++i) {
        float nx = std::clamp(x + dx/steps, -WORLD_LIMIT, WORLD_LIMIT);
        float nz = std::clamp(z + dz/steps, -WORLD_LIMIT, WORLD_LIMIT);
        if (dx && floorHeight(nx,z) < y-0.35f && !blockedByWorld(nx,y,z)) x = nx;
        if (dz && floorHeight(x,nz) < y-0.35f && !blockedByWorld(x,y,nz)) z = nz;
        float ny = std::clamp(y + up/steps, floorHeight(x,z) + 0.8f, MAX_CAMERA_HEIGHT);
        if (ny != y && !blockedByWorld(x,ny,z)) y = ny;
    }
}

void Camera::apply() const {
    // نعطي gluLookAt موضع العين ثم نقطة أمامها ثم اتجاه الأعلى.
    float horizontal = yaw * pi / 180;
    float vertical = pitch * pi / 180;
    float lookX = sinf(horizontal) * cosf(vertical);
    float lookY = sinf(vertical);
    float lookZ = -cosf(horizontal) * cosf(vertical);
    gluLookAt(x, y, z,
              x + lookX, y + lookY, z + lookZ,
              0, 1, 0);
}
