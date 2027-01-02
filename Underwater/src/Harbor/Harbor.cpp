#include "Environment/Terrain.h"
#include "Harbor/Harbor.h"
#include "Common/Collision.h"
#include "Common/Audio.h"
#include "Common/Model.h"
#include "Common/Shapes.h"

#include "Vehicles/BoatCar.h"
#include "Vehicles/Submarine.h"

static Model boat;


// نهتم هنا فقط بمواقع عناصر المرفأ داخل المدينة.
static constexpr float parkingZ = 10;
static constexpr float buttonX = -8.7f, buttonZ = 13;
static constexpr float padX = -10, padY = -12.85f;
static float padZ;
static Launch launch;
static bool tracking = false;

void loadHarbor() {
    padZ = trenchCenter(padX);
    // نحمّل النموذج مرة واحدة ونرسمه في أربعة مواضع.
    loadModel(boat,"BoatCar");
}

static void shadow() {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(0.08f,0.14f,0.22f,0.64f);
    glVertex3f(0,0.013f,0);
    glColor4f(0.08f,0.14f,0.22f,0);
    for (int i=0; i<=24; ++i) {
        float a=i*pi/12;
        glVertex3f(1.7f*cosf(a),0.013f,2.95f*sinf(a));
    }
    glEnd();
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

// نرسم القوارب في أماكنها الحالية ثم الزجاج الشفاف.
static void drawCars() {
    for (int pass=0;pass<2;pass++) {
        if (pass==1) {
            glEnable(GL_BLEND);
            glDepthMask(GL_FALSE);
        }
        for (const BoatCar& car : cars) {
            glPushMatrix();
            glTranslatef(car.x,.045f,car.z);
            glRotatef(-car.yaw,0,1,0);
            if (pass==0) {
                shadow();
                drawMesh(boat.fixed);
            } else drawMesh(boat.glass,.3f);
            glPopMatrix();
        }
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}

void drawLaunchButton(bool busy) {
    pole(0,0,0,0.47f,0.16f,navy);
    pole(0,0.16f,0,0.29f,0.86f,gold);
    pole(0,0.51f,0,0.30f,0.10f,navy);
    pole(0,0.71f,0,0.30f,0.10f,navy);
    block(0,1.09f,0,1.16f,0.23f,0.86f,navy);
    pole(0,1.20f,0,0.34f,0.06f,cream);
    pole(0,1.26f,0,0.26f,busy ? 0.045f : 0.16f,red);
    ball(0.45f,1.21f,0,0.068f,busy ? red : Color{80,255,132});
    // حرف F على الجهة المواجهة للقوارب.
    block(0.11f,1.09f,-0.44f,0.035f,0.18f,0.02f,cream);
    block(0.036f,1.17f,-0.44f,0.17f,0.03f,0.02f,cream);
    block(0.05f,1.09f,-0.44f,0.14f,0.03f,0.02f,cream);
}

bool inHarbor(float x, float z) {
    return x>-10 && x<13 && z>5 && z<15;
}

// نترك للغواصة مسافة أمان حول مسار الإطلاق.
bool nearLaunchPad(float x,float z) {
    return hypotf(x-padX,z-padZ) < 5;
}

bool blockedByHarbor(float x, float y, float z) {
    if (y<2.2f && blocksCar(x,z)) return true;
    if (sub.contains(x,y,z) || blockedByPier(x,y,z)) return true;
    if (y<padY+0.38f && hitsCylinder(x-padX,z-padZ,2.5f)) return true;
    if (y<padY+2.9f && hitsCylinder(x-padX-0.61f,z-padZ-1.8f,0.6f)) return true;
    float h = y - padY - launch.height();
    float radius = h<2.9f ? 1.94f : 1.13f;
    return h>-0.24f && h<9.2f && hitsCylinder(x-padX,z-padZ-launch.offset(),radius);
}

static void followRocket(Camera& camera) {
    // عند الخروج من الخندق نُبعد الكاميرا قليلًا لإظهار المدينة خلف الصاروخ.
    float height = std::min(padY + launch.height(), 10.0f);
    // يبدأ الانتقال عند الارتفاع -٣. نحصر النسبة بين صفر وواحد.
    float progress = std::clamp((height+3)/14,0.0f,1.0f);
    camera.x = padX + 12 - 3*progress;
    camera.z = padZ - 3.8f + 15*progress;
    camera.y = height + 6.5f + 3*progress;
    float dx = padX-camera.x, dz = padZ-camera.z;
    camera.yaw = atan2f(dx,-dz)*180/pi;
    // زاوية الميل تعتمد على فرق الارتفاع والمسافة الأفقية إلى الصاروخ.
    float horizontal = hypotf(dx,dz);
    float vertical = height + 4.25f - camera.y;
    camera.pitch = atan2f(vertical,horizontal)*180/pi;
}

void harborView(Camera& camera, int key) {
    camera = Camera{};
    tracking = key=='T';
    if (key=='H') {
        camera.x = 7.5f;
        camera.y = 6.5f;
        camera.z = parkingZ-15;
        camera.yaw = -161;
        camera.pitch = -17;
    } else if (key=='B') {
        camera.x = buttonX;
        camera.y = 2.2f;
        camera.z = buttonZ-2.7f;
        camera.yaw = 180;
        camera.pitch = -19;
    } else followRocket(camera);
}

void stopTracking() {
    tracking = false;
}

void tryLaunch(Camera& camera) {
    if (camera.orbit || camera.y>3 || launch.flying) return;
    if (hypotf(camera.x-buttonX,camera.z-buttonZ)>3) return;
    launch.start();
    rocketSound();
    harborView(camera,'T');
}

void updateHarbor(Camera& camera, float dt) {
    bool wasFlying = launch.flying;
    launch.update(dt);
    if (wasFlying && !launch.flying) {
        // بعد خروج الصاروخ من مجال الرؤية نعيد تجهيز المنصة.
        launch.seconds = 0;
        if (tracking || (!sub.aboard && driver<0 && camera.y<0 && blockedByHarbor(camera.x,camera.y,camera.z)))
            harborView(camera,'B');
    }
    if (tracking) followRocket(camera);
}

// نثبت الضوء في إحداثيات المنصة قبل تحريك الصاروخ.
static void lightPlatform() {
    GLfloat lamp[] = {0.61f,2.31f,1.58f,1};
    GLfloat direction[] = {-0.36f,0.08f,-1};
    GLfloat warm[] = {0.88f,0.75f,0.46f,1};
    glEnable(GL_LIGHT1);
    glLightfv(GL_LIGHT1,GL_POSITION,lamp);
    glLightfv(GL_LIGHT1,GL_SPOT_DIRECTION,direction);
    glLightfv(GL_LIGHT1,GL_DIFFUSE,warm);
    glLightf(GL_LIGHT1,GL_SPOT_CUTOFF,39);
    glLightf(GL_LIGHT1,GL_SPOT_EXPONENT,5);
}

static void drawLaunchSite(float time) {
    glPushMatrix();
    glTranslatef(padX,padY,padZ);
    // عمود من قاع الخندق، والمنصة أصغر قليلًا حتى لا تتقاطع مع الجدار.
    pole(0,-4.5f,0,1.06f,3.45f,navy);
    glPushMatrix();
    glScalef(0.76f,1,0.76f);
    drawPlatform();
    glPopMatrix();

    lightPlatform();
    glTranslatef(0,launch.height(),launch.offset());
    glRotatef(108,0,1,0);
    drawRocket(launch.flying,time);
    glPopMatrix();
}

void drawHarbor(float time) {
    glPushAttrib(GL_ENABLE_BIT | GL_LIGHTING_BIT | GL_CURRENT_BIT);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_NORMALIZE);
    GLfloat sun[] = {-0.42f,0.86f,-0.36f,0};
    GLfloat light[] = {0.56f,0.52f,0.48f,1};
    GLfloat ambient[] = {0.54f,0.57f,0.63f,1};
    glLightfv(GL_LIGHT0,GL_POSITION,sun);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,light);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ambient);

    glPushMatrix();
    glTranslatef(0,0,parkingZ);
    drawParking();
    glPopMatrix();
    drawCars();
    if (!sub.aboard) sub.draw();
    glPushMatrix();
    glTranslatef(buttonX,0,buttonZ);
    drawLaunchButton(launch.flying);
    glPopMatrix();

    drawLaunchSite(time);
    glPopAttrib();
}
