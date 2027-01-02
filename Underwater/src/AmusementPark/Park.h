#pragma once
#include "Core/Camera.h"

void loadPark();
void drawPark();
void updatePark(float dt);
void parkView(Camera& camera, int key);
void parkControl(const Camera& camera, int key);
bool inPark(float x, float z);
bool blockedByPark(float x, float y, float z);

void drawWheel(float angle);
void loadCarousel();
void drawCarousel(float angle);
