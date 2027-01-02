#include "Core/Scene.h"
#include "Core/Input.h"
#include "Common/Audio.h"
#include "Common/Signs.h"
#include "Environment/Terrain.h"
#include "Environment/Water.h"
#include "Neighborhood/Neighborhood.h"
#include "AmusementPark/Park.h"
#include "Harbor/Harbor.h"
#include "Vehicles/Submarine.h"
#include "Restaurant/Restaurant.h"
#include <stdexcept>

static float timeInWater = 0;

// تُحمّل المجسمات والخامات مرة واحدة بعد تهيئة OpenGL.
void loadScene(HDC dc, Camera& camera) {
    loadNeighborhood();
    loadPark();
    loadHarbor();
    if (!loadSigns(dc)) throw std::runtime_error("Cannot load restaurant signs");
    selectView(camera,'1');
}

void updateScene(Camera& camera, float dt) {
    // نحرّك الزائر أولاً حتى تعتمد الأبواب والأصوات موقعه الجديد.
    updateMovement(camera,dt);
    updateDoors(dt, camera);
    restaurant.update(dt,camera.x,camera.z-restaurantZ);
    updatePark(dt);
    updateHarbor(camera,dt);
    updateAudio(camera,dt);
    timeInWater += dt;
}

void drawScene(const Camera& camera, int width, int height) {
    if (width <= 0 || height <= 0) return;
    prepareWater(camera,width,height,timeInWater);
    drawTerrain(timeInWater);

    // من الداخل نرسم المدينة أولاً حتى تظهر خلف نوافذ المطعم.
    bool inside = inRestaurant(camera.x,camera.z);
    if (!inside) drawRestaurant(camera);
    drawSeaweed(timeInWater);
    drawPark();
    drawHarbor(timeInWater);
    drawNeighborhood();
    if (inside) drawRestaurant(camera);

    // نرسم الفقاعات الشفافة ثم لوحة القيادة فوق المشهد.
    drawBubbles(camera,timeInWater);
    if (sub.aboard) drawCabin();
}
