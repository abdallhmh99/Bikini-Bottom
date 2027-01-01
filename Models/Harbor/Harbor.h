#pragma once
#include "World.h"

// وحدات مستقلة. نقطة الأصل للموقف في وسط الصف، وللمنصة على سطحها.
void loadHarbor();
void drawParking();
void drawLaunchButton(bool busy);
void drawPlatform();
void drawRocket(bool flying, float time);

struct Launch {
    float seconds = 0;
    static constexpr float duration = 8;
    bool flying = false;
    float height() const { return 3.0f * seconds; }
    float offset() const { return 0.95f * sinf(2.4f * seconds); }
    void start();
    void update(float dt);
};
