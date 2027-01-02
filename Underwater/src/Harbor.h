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
    static constexpr float duration = 13;
    bool flying = false;
    float height() const { return 3.0f * seconds; }
    float offset() const { return 0.95f * sinf(2.4f * seconds); }
    void start();
    void update(float dt);
};

bool inHarbor(float x,float z);
bool nearLaunchPad(float x,float z);
bool blockedByPier(float x,float y,float z);
void marinaName();
bool blockedByHarbor(float x,float y,float z);
void drawHarbor(float time);
void harborView(Camera& camera,int key);
void tryLaunch(Camera& camera);
void stopTracking();
void updateHarbor(Camera& camera,float dt);
