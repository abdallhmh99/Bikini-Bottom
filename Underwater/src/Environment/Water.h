#pragma once
#include "Core/Camera.h"

void prepareWater(const Camera& camera, int width, int height, float time);
void drawSeaweed(float time);
void drawBubbles(const Camera& camera, float time);
