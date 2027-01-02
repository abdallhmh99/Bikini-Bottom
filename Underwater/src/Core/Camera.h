#pragma once
#include "Core/World.h"

// المحور Y للارتفاع. سطح الرمل في وسط المدينة عند الصفر.
class Camera {
public:
    float x = 0, y = 14, z = 40;
    float yaw = 0, pitch = -18;
    bool orbit = false;
    float radius = 42;

    void turn(float horizontal, float vertical);
    void move(float forward, float side, float up);
    void apply() const;

private:
    void moveInOrbit(float angle, float forward);
};
