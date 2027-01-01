#pragma once
#include "World.h"

struct BoatCar {
    float x, z;
    float yaw=0;
    void position(float right,float back,float& worldX,float& worldZ) const;
    bool contains(float px,float pz) const;
};

extern BoatCar cars[4];
extern int driver;
bool blocksCar(float x,float z);
void useCar(Camera& camera);
void findCar(Camera& camera);
void drive(Camera& camera,const bool keys[],float dt);
