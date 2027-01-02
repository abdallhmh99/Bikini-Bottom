#include "Neighborhood/Neighborhood.h"
#include "Environment/Terrain.h"
#include "Core/Config.h"
#include "Vehicles/BoatCar.h"
#include "Harbor/Harbor.h"
#include "Vehicles/Submarine.h"
#include "AmusementPark/Park.h"
#include "Restaurant/Restaurant.h"

BoatCar cars[4]={{-5.4f,10},{-1.8f,10},{1.8f,10},{5.4f,10}};
int driver=-1;

// الاتجاه الأمامي للقارب هو Z السالب، مثل الكاميرا.
void BoatCar::position(float right,float back,float& worldX,float& worldZ) const {
    float a=yaw*pi/180;
    worldX=x+right*cosf(a)-back*sinf(a);
    worldZ=z+right*sinf(a)+back*cosf(a);
}

bool BoatCar::contains(float px,float pz) const {
    float a=yaw*pi/180;
    float dx=px-x, dz=pz-z;
    return fabsf(dx*cosf(a)+dz*sinf(a))<1.23f &&
           fabsf(dz*cosf(a)-dx*sinf(a))<2.52f;
}

bool blocksCar(float x,float z) {
    for (const BoatCar& car : cars)
        if (car.contains(x,z)) return true;
    return false;
}

static bool obstacle(float x,float z) {
    if (fabsf(x)>63 || z < -22 || z>trenchCenter(x)-6.4f || z<farTrench(x)+6.4f)
        return true;
    if (floorHeight(x,z)>.12f || blockedByRestaurant(x,1.6f,z) ||
        blockedByNeighborhood(x,1.6f,z) || blockedByPark(x,1.6f,z)) return true;
    return blockedByPier(x,1.6f,z) || sub.contains(x,1.6f,z) || sub.contains(x,.6f,z);
}

// نختبر الجانبين والمقدمة والمؤخرة قبل اعتماد الموضع الجديد.
static bool canDrive(const BoatCar& next) {
    for (int i=-2;i<=2;i++) {
        for (float side : {-1.f,0.f,1.f}) {
            float x,z;
            next.position(side,i*1.15f,x,z);
            if (obstacle(x,z)) return false;
            for (int j=0;j<4;j++)
                if (j!=driver && cars[j].contains(x,z)) return false;
        }
    }
    return true;
}

static bool standBeside(Camera& camera,const BoatCar& car) {
    // نجرب الجانبين أولاً ثم مقدمة القارب ومؤخرته.
    const float spots[][2]={{-1.65f,0},{1.65f,0},{0,-3},{0,3},
                            {-1.65f,-1.4f},{1.65f,-1.4f},{-1.65f,1.4f},{1.65f,1.4f}};
    for (auto& spot : spots) {
        float x,z;
        car.position(spot[0],spot[1],x,z);
        if (obstacle(x,z) || blocksCar(x,z)) continue;
        camera=Camera{};
        camera.x=x; camera.z=z; camera.y=1.68f;
        camera.yaw=atan2f(car.x-x,z-car.z)*180/pi;
        camera.pitch=-14;
        return true;
    }
    return false;
}

static int recent=0;
void findCar(Camera& camera) {
    stopTracking();
    standBeside(camera,cars[recent]);
}

static void driverSeat(Camera& camera) {
    // موضع العين من ملف Pivots.json.
    cars[driver].position(-.27f,.2f,camera.x,camera.z);
    camera.y=1.76f;
}

void useCar(Camera& camera) {
    if (driver>=0) {
        BoatCar& car=cars[driver];
        if (!standBeside(camera,car)) return;
        car.speed=0;
        driver=-1;
        return;
    }
    if (camera.orbit || camera.y>2.6f) return;
    float nearest=3.3f;
    for (int i=0;i<4;i++) {
        float distance=hypotf(camera.x-cars[i].x,camera.z-cars[i].z);
        if (distance<nearest) {nearest=distance; driver=i;}
    }
    if (driver<0) return;
    stopTracking();
    recent=driver;
    camera=Camera{};
    camera.yaw=cars[driver].yaw;
    camera.pitch=-8;
    driverSeat(camera);
}

void drive(Camera& camera,const bool keys[],float dt) {
    BoatCar& car=cars[driver];
    // تسارع قصير للمحرك، مع التوقف فور ترك زري الحركة.
    float target=(keys['W']-keys['S'])*boatSpeed;
    if (target==0) car.speed=0;
    else car.speed+=std::clamp(target-car.speed,-7*dt,7*dt);
    // المسافة تساوي السرعة مضروبة بزمن الإطار. تنعكس إشارة الدوران عند الرجوع.
    float step = car.speed * dt;
    float steering = keys['D'] - keys['A'];
    float turn = steering * step * 13;
    if (step!=0) {
        // نجرّب الموضع الجديد على نسخة قبل تحريك القارب والكاميرا.
        BoatCar next=car;
        next.yaw+=turn;
        next.position(0,-step,next.x,next.z);
        if (canDrive(next)) {
            car=next;
            camera.yaw+=turn;
        } else car.speed=0;
    }
    camera.turn((keys[VK_RIGHT]-keys[VK_LEFT])* TURN_SPEED * dt,
                (keys[VK_UP]-keys[VK_DOWN])* TURN_SPEED * dt);
    driverSeat(camera);
}
