#pragma once
#include "World.h"

void startAudio(HWND window);
void updateAudio(const Camera& camera,float dt);
void rocketSound();
void toggleAudio();
void stopAudio();
