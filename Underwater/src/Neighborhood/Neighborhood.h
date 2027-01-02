#pragma once
#include "Core/Camera.h"

void loadNeighborhood();
void drawNeighborhood();
void neighborhoodView(Camera& camera, int key);
void interact(const Camera& camera, int key);
void updateDoors(float dt, const Camera& camera);
bool blockedByNeighborhood(float x, float y, float z);
bool inNeighborhood(float x, float z);
void drawReefProp(const char* name,float x,float z,float size);
