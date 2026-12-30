#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <algorithm>
#include <cmath>

constexpr float pi = 3.14159265f;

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
};

float trenchCenter(float x);
float farTrench(float x);
float floorHeight(float x, float z);
void drawTerrain(float time);
void loadNeighborhood();
void drawNeighborhood();
void neighborhoodView(Camera& camera, int key);
void interact(const Camera& camera, int key);
void updateDoors(float dt, const Camera& camera);
bool blockedByNeighborhood(float x, float y, float z);
bool inNeighborhood(float x, float z);
void drawScene(const Camera& camera, int width, int height, float time);
