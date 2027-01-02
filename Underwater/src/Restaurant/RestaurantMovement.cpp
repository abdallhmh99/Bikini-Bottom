#include "Restaurant/Restaurant.h"
#include "Common/Collision.h"

static bool nearDoor(const Door& door,float x,float z) {
    return hitsBox(x-door.x,z-door.z,door.width/2+.2f,.53f);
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

// نترك مسافة للزائر حول الجدران والأثاث.
static constexpr float visitorRadius = .2f;

static bool canPass(const Door& door, float x) {
    // slide يساوي صفراً عند الإغلاق وواحداً عند الفتح الكامل.
    float halfOpening = door.width * door.slide / 2;
    return fabsf(x-door.x) + visitorRadius < halfOpening;
}

struct Obstacle {
    float x, z, width, depth;
};

static bool hitsFurniture(float x, float z) {
    // مركز كل قطعة على الأرض ثم عرضها وعمقها.
    static const Obstacle items[] = {
        {signX,signZ,.35f,.38f}, {0,0,4.06f,1},  // اللافتة وقارب المحاسبة
        {-4.3f,-4.26f,2.6f,1.25f}, {-.35f,-3.48f,3.46f,1.13f}, {-6.87f,-4.17f,1.5f,1.45f}, // المطبخ
        {2.91f,-3.27f,1.26f,1.26f}, {6.15f,-2.82f,2.11f,1.1f}, {6.18f,-4,.85f,.78f} // المكتب
    };
    for (const Obstacle& item : items) {
        if (hitsBox(x-item.x, z-item.z, item.width/2+visitorRadius,
                    item.depth/2+visitorRadius)) return true;
    }
    for (TablePosition table : tables) {
        float dx = x-table.x, dz = z-table.z;
        if (hitsCylinder(dx,dz,.78f+visitorRadius)) return true;
        // تتوزع ثلاثة مقاعد حول الطاولة بفاصل ١٢٠ درجة.
        for (int i=0; i<3; i++) {
            float angle = i*2*pi/3;
            float seatX = 1.14f*sinf(angle);
            float seatZ = 1.14f*cosf(angle);
            if (hitsCylinder(dx-seatX,dz-seatZ,.31f+visitorRadius)) return true;
        }
    }
    return false;
}

static bool hitsWall(float x, float z, float cx, float cz, float width, float depth) {
    return hitsBox(x-cx,z-cz,width/2+visitorRadius,depth/2+visitorRadius);
}

bool Restaurant::blocked(float x, float z) const {
    // للجدار الأمامي باب واحد، وللفاصل الداخلي بابان.
    if (hitsWall(x,z,0,5,16,.58f) && !canPass(front,x)) return true;
    if (hitsWall(x,z,0,partition,16,.46f) && !canPass(kitchen,x) && !canPass(office,x)) return true;

    if (hitsWall(x,z,0,-5,16,.4f) || hitsWall(x,z,2,-3.13f,.18f,3.75f)) return true;
    for (float side : {-1.f,1.f}) {
        if (hitsWall(x,z,8*side,0,.94f,10.75f)) return true;
        if (hitsWall(x,z,4.83f*side,5.16f,6.97f,.86f)) return true;
        if (hitsWall(x,z,9*side,5.86f,.78f,.5f)) return true;
    }
    return hitsFurniture(x,z);
}

Restaurant restaurant;

bool inRestaurant(float x,float z) {
    return fabsf(x)<10.6f && fabsf(z-restaurantZ)<9.5f;
}

bool blockedByRestaurant(float x,float y,float z) {
    if (!inRestaurant(x,z)) return false;
    z-=restaurantZ;
    if (hitsBox(x+2.3f,z,1.6f,.9f) && y>7.5f && y<11) return true;
    if (hitsBox(x,z,8.7f,5.8f)) {
        // يبقى الزائر تحت السقف، ويمكن للكاميرا المرور فوقه من الخارج.
        float arch = std::max(0.f, 1-z*z/28.f);
        float top = 4.2f + 4.32f*sqrtf(arch);
        if (y>2.54f && y<top) return true;
    }
    if (hitsBox(x-signX,z-signZ,1.8f,.45f) && y>1.35f && y<4.4f) return true;
    return y<=2.54f && restaurant.blocked(x,z);
}

// M عند الباب، و N لمشاهدة الواجهة من الخارج.
void restaurantView(Camera& camera, int key) {
    camera = Camera{};
    if (key == 'M') {
        camera.y = 1.68f;
        camera.z = restaurantZ + 6.84f;
        camera.pitch = 0;
    } else {
        camera.x = 13;
        camera.y = 9;
        camera.z = restaurantZ + 21;
        camera.yaw = -33;
        camera.pitch = -13;
    }
}
