#pragma once
#include "Core/Camera.h"

struct Submarine {
    float x=10.1f, y=1.65f, z=9.4f;
    float yaw=0, speed=0;
    bool aboard=false;
    bool contains(float px,float py,float pz) const;
    void approach(Camera& camera);
    void drive(Camera& camera,const bool keys[],float dt);
    void draw() const;
};

extern Submarine sub;
void boardVehicle(Camera& camera);
void drawCabin();
