#include "Restaurant.h"

static bool nearDoor(const Door& door,float x,float z) {
    return fabsf(z-door.z)<.53f && fabsf(x-door.x)<door.width/2+.2f;
}

void Restaurant::interact(float x,float z) {
    for (Door* d : {&front,&kitchen,&office}) {
        if (hypotf(x-d->x,z-d->z)<2.15f) {
            if (!d->open || !nearDoor(*d,x,z)) d->open=!d->open;
            return;
        }
    }
}

void Restaurant::update(float dt,float x,float z) {
    for (Door* d : {&front,&kitchen,&office}) {
        if (!d->open && d->slide>0 && nearDoor(*d,x,z)) d->open=true;
        float step=d->open?1.65f:-1.65f;
        d->slide=std::clamp(d->slide+dt*step,0.f,1.f);
    }
}

bool Restaurant::blocked(float x,float z) const {
    const float r=.2f;
    auto box=[&](float cx,float cz,float width,float depth) {
        return fabsf(x-cx)<width/2+r && fabsf(z-cz)<depth/2+r;
    };
    auto pass=[&](const Door& d) {
        return fabsf(x-d.x)+r < d.width*d.slide/2;
    };
    if (box(0,5,16,.58f) && !pass(front)) return true;
    if (box(0,partition,16,.46f) && !pass(kitchen) && !pass(office)) return true;
    if (box(0,-5,16,.4f) || box(2,-3.13f,.18f,3.75f)) return true;
    for (float s : {-1.f,1.f}) {
        if (box(8*s,0,.94f,10.75f) || box(4.83f*s,5.16f,6.97f,.86f)) return true;
        if (box(9*s,5.86f,.78f,.5f)) return true;
    }
    if (box(signX,signZ,.35f,.38f) || box(0,0,4.06f,1)) return true;
    if (box(-4.3f,-4.26f,2.6f,1.25f) || box(-.35f,-3.48f,3.46f,1.13f) || box(-6.87f,-4.17f,1.5f,1.45f)) return true;
    if (box(2.91f,-3.27f,1.26f,1.26f) || box(6.15f,-2.82f,2.11f,1.1f)
        || box(6.18f,-4,.85f,.78f)) return true;
    for (TablePosition p : tables) {
        if (hypotf(x-p.x,z-p.z)<.78f+r) return true;
        for (int i=0;i<3;i++) {
            float a=i*2*pi/3;
            if (hypotf(x-p.x-1.14f*sinf(a),z-p.z-1.14f*cosf(a))<.31f+r) return true;
        }
    }
    return false;
}

Restaurant restaurant;

bool inRestaurant(float x,float z) {
    return fabsf(x)<10.6f && fabsf(z-restaurantZ)<9.5f;
}

bool blockedByRestaurant(float x,float y,float z) {
    if (!inRestaurant(x,z)) return false;
    z-=restaurantZ;
    if (fabsf(x+2.3f)<1.6f && fabsf(z)<.9f && y>7.5f && y<11) return true;
    if (fabsf(x)<8.7f && fabsf(z)<5.8f) {
        // يبقى الزائر تحت السقف، ويمكن للكاميرا المرور فوقه من الخارج.
        float top=4.2f+4.32f*sqrtf(std::max(0.f,1-z*z/28.f));
        if (y>2.54f && y<top) return true;
    }
    if (fabsf(x-signX)<1.8f && fabsf(z-signZ)<.45f && y>1.35f && y<4.4f) return true;
    return y<=2.54f && restaurant.blocked(x,z);
}
