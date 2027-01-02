#include "Neighborhood/Neighborhood.h"
#include "Environment/Terrain.h"
#include "Core/Config.h"
#include "Vehicles/Submarine.h"
#include "Common/Collision.h"
#include "Vehicles/BoatCar.h"
#include "Harbor/Harbor.h"
#include "AmusementPark/Park.h"
#include "Restaurant/Restaurant.h"

Submarine sub;

bool Submarine::contains(float px,float py,float pz) const {
    float a=yaw*pi/180;
    float dx=px-x, dz=pz-z;
    float side=dx*cosf(a)+dz*sinf(a);
    float back=dz*cosf(a)-dx*sinf(a);
    return fabsf(py-y)<1.62f && fabsf(side)<1.35f && fabsf(back)<2.42f;
}

// نختبر مكاناً خالياً بجوار الغواصة سواء كانت فوق المدينة أو داخل الخندق.
void Submarine::approach(Camera& camera) {
    for (int i=0;i<24;i++) {
        float angle=(yaw+150+(i%12)*30)*pi/180;
        float distance=i<12?4.85f:2.85f;
        float px=x-distance*sinf(angle), pz=z+distance*cosf(angle);
        if (fabsf(px)>WORLD_LIMIT || fabsf(pz)>WORLD_LIMIT || floorHeight(px,pz)>y-.8f) continue;
        if (blockedByWorld(px,y,pz)) continue;
        bool nearBoat=false;
        for (const BoatCar& car : cars)
            if (y<2.6f && hypotf(px-car.x,pz-car.z)<3.3f) nearBoat=true;
        if (nearBoat) continue;
        stopTracking();
        camera=Camera{};
        camera.x=px; camera.y=y; camera.z=pz;
        camera.yaw=angle*180/pi;
        camera.pitch=0;
        aboard=false;
        speed=0;
        return;
    }
}

void boardVehicle(Camera& camera) {
    if (sub.aboard) {sub.approach(camera); return;}
    if (driver>=0) {useCar(camera); return;}
    if (camera.orbit) return;
    float distance=hypotf(camera.x-sub.x,camera.z-sub.z);
    bool nearSub=distance<5 && fabsf(camera.y-sub.y)<1.9f;
    for (const BoatCar& car : cars)
        if (camera.y<2.6f && hypotf(camera.x-car.x,camera.z-car.z)<std::min(distance,3.3f)) nearSub=false;
    if (!nearSub) {useCar(camera); return;}
    stopTracking();
    sub.aboard=true;
    camera.x=sub.x; camera.y=sub.y; camera.z=sub.z;
    camera.yaw=sub.yaw; camera.pitch=0;
}

// نفحص الرصيف والقوارب فقط، لأن فحص المرفأ الكامل يشمل الغواصة نفسها.
static bool hitsDockOrBoat(float x,float y,float z) {
    if (blockedByPier(x,y-1.4f,z)) return true;
    return y < 3.6f && blocksCar(x,z);
}

static bool clearWater(float x,float y,float z) {
    const float baseClearance = 1.45f;
    const float hullClearance = 1.35f;
    const float radius = 2.25f;

    // أولاً نفحص مركز الغواصة، ونسمح بالمرور فوق المباني المرتفعة.
    if (fabsf(x) > 62 || fabsf(z) > 62 || y > 24) return false;
    if (y < floorHeight(x,z) + baseClearance) return false;
    if (nearLaunchPad(x,z) || hitsDockOrBoat(x,y,z)) return false;
    if (y < 11 && inNeighborhood(x,z) && fabsf(z-6) < 6.6f) return false;
    if (y < 12 && (inPark(x,z) || inRestaurant(x,z))) return false;

    // ثم نفحص ثماني نقاط حول الهيكل كي لا يدخل طرفه في جدار أو صخرة.
    float bottom = y - hullClearance;
    for (int i=0; i<8; i++) {
        float angle = i*pi/4;
        float px = x + radius*cosf(angle);
        float pz = z + radius*sinf(angle);
        if (y < floorHeight(px,pz) + hullClearance) return false;
        if (hitsDockOrBoat(px,y,pz)) return false;
        if (y >= 12) continue;
        if (blockedByRestaurant(px,bottom,pz)) return false;
        if (blockedByPark(px,bottom,pz)) return false;
        if (blockedByNeighborhood(px,bottom,pz)) return false;
    }
    return true;
}

void Submarine::drive(Camera& camera,const bool keys[],float dt) {
    camera.turn((keys['D']-keys['A']+keys[VK_RIGHT]-keys[VK_LEFT])* TURN_SPEED * dt,
                (keys[VK_UP]-keys[VK_DOWN])* TURN_SPEED * dt);
    yaw=camera.yaw;
    float a=yaw*pi/180;
    // نفصل الحركة الأفقية عن الغوص حتى يمكن الصعود عند وجود جدار أمامنا.
    float forward=(keys['W']-keys['S'])*5*dt;
    float up=(keys['E']-keys['Q'])*4*dt;
    float nx=x+forward*sinf(a), nz=z-forward*cosf(a);
    speed=0;
    if (up && clearWater(x,y+up,z)) {y+=up; speed=4;}
    if (forward && clearWater(nx,y,nz)) {x=nx; z=nz; speed=5;}
    camera.x=x; camera.y=y; camera.z=z;
}
