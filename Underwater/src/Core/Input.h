#pragma once
#include "Core/Camera.h"

void keyDown(Camera& camera, int key);
void keyUp(int key);
void releaseKeys();
void dragView(Camera& camera, int dx, int dy);
void selectView(Camera& camera, int key);
void updateMovement(Camera& camera, float dt);
