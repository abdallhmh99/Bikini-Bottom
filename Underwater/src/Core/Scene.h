#pragma once
#include "Core/Camera.h"

void loadScene(HDC dc, Camera& camera);
void updateScene(Camera& camera, float dt);
void drawScene(const Camera& camera, int width, int height);
