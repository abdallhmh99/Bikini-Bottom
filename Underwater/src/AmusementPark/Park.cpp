#include "AmusementPark/Park.h"
#include "Common/Collision.h"
#include "Common/Model.h"
#include "Common/Shapes.h"

static Model booth, slide, garden;
static bool wheelOn = true, carouselOn = true;
static float wheelAngle = 0, carouselAngle = 0;
// نستخدم المواضع نفسها في الرسم والتصادم. الطريق يمر بين الصفين.
static constexpr float wheelX = 17.5f, wheelZ = -10.8f;
static constexpr float carouselX = 33.25f, carouselZ = -11.5f;
static constexpr float boothX = 21.4f, boothZ = 2.4f;
static constexpr float slideX = 39, slideZ = -1.8f;
static constexpr float gardenX = 25;

void loadPark() {
    loadModel(booth, "ReefBooth");
    loadModel(slide, "SplashSlide");
    loadModel(garden, "ReefGarden");
    loadCarousel();
}

void parkView(Camera& camera, int key) {
    camera = Camera{};
    if (key == '9') {
        camera.x = 26;
        camera.y = 11.9f;
        camera.z = 20;
        camera.pitch = -19.5f;
    } else {
        camera.x = boothX;
        camera.y = 1.57f;
        camera.z = boothZ + 3.4f;
        camera.pitch = 0;
    }
}

void parkControl(const Camera& c, int key) {
    // المفتاحان يعملان داخل الكابينة فقط.
    float dz = c.z - boothZ;
    if (c.orbit || fabsf(c.x-boothX)>1.7f || dz<0.55f || dz>1.4f || c.y>2.37f) return;
    if (key=='F') wheelOn = !wheelOn;
    if (key=='L') carouselOn = !carouselOn;
}

void updatePark(float dt) {
    if (wheelOn) wheelAngle = fmodf(wheelAngle + 14*dt, 360);
    if (carouselOn) carouselAngle = fmodf(carouselAngle + 36*dt, 360);
}

bool inPark(float x, float z) {
    return x>11 && x<45 && z>-15.6f && z<7;
}

bool blockedByPark(float x, float y, float z) {
    if (!inPark(x,z)) return false;
    // نبقي مسافة حول مسار المقاعد حتى مع توقف اللعبة.
    if (y<10.6f && hitsBox(x-wheelX,z-wheelZ,5.2f,1.15f)) return true;
    if (y<6.35f && hitsBox(x-wheelX,z-wheelZ,2.9f,2)) return true;
    if (y<6.2f && hitsCylinder(x-carouselX,z-carouselZ,3.35f)) return true;
    if (y>5.4f) return false;
    // يبقى الزائر أمام حاجز لوحة التحكم والنوافذ الجانبية.
    float dx = x-boothX, dz = z-boothZ;
    if (fabsf(dx)<2.12f && dz>-1.55f && dz<1.5f && y<2.6f &&
        (dz<0.83f || fabsf(dx)>1.65f)) return true;
    // نفحص العوائق على ارتفاعات متتالية من العين حتى القدمين.
    float bottom = std::max(0.34f,y-1.52f);
    if (hitsBox(dx,dz,2.65f,2.2f) &&
        hitsMeshVertical(booth.fixed,{dx,y,dz},bottom)) return true;
    if (hitsBox(x-slideX,z-slideZ,3.1f,4.6f) &&
        hitsMeshVertical(slide.fixed,{x-slideX,y,z-slideZ},bottom)) return true;
    return hitsMeshVertical(garden.fixed,{x-gardenX,y,z},bottom);
}

static void button(float x, bool on, bool left) {
    // حرف F أو L بجانب المفتاح ومصباح يوضح حالته.
    block(x-0.44f,1.42f,-0.93f,0.05f,0.37f,0.03f,cream);
    block(x-0.35f,left ? 1.58f : 1.26f,-0.93f,0.21f,0.05f,0.03f,cream);
    if (left) block(x-0.36f,1.43f,-0.93f,0.18f,0.05f,0.03f,cream);
    ball(x+0.31f,1.42f,-0.93f,0.14f,on ? Color{69,255,105} : red);
    glPushMatrix();
    glTranslatef(x,1.42f,-0.92f);
    glRotatef(on ? 52 : 128,1,0,0);
    pole(0,0,0,0.04f,0.3f,gold);
    ball(0,0.3f,0,0.085f,cream);
    glPopMatrix();
}

static void shadow(float x, float z, float width, float depth) {
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(0.04f,0.11f,0.18f,0.47f);
    glVertex3f(x,0.016f,z);
    glColor4f(0.04f,0.11f,0.18f,0);
    for (int i=0; i<=24; i++)
        glVertex3f(x+width*cosf(i*pi/12),0.016f,z+depth*sinf(i*pi/12));
    glEnd();
}

void drawPark() {
    glPushAttrib(GL_LIGHTING_BIT | GL_ENABLE_BIT | GL_CURRENT_BIT);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    GLfloat sun[] = {-0.4f,0.8f,0.55f,0};
    GLfloat light[] = {0.55f,0.56f,0.6f,1};
    glLightfv(GL_LIGHT0,GL_POSITION,sun);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,light);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,light);

    // ظلال خفيفة على رمل المشهد مباشرة.
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE);
    shadow(wheelX+0.5f,wheelZ,5.8f,2.6f);
    shadow(carouselX,carouselZ,4,3.8f);
    shadow(boothX,boothZ,3.1f,2.1f);
    shadow(slideX,slideZ,2.2f,3.6f);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);

    glPushMatrix();
    glTranslatef(wheelX,-0.05f,wheelZ);
    drawWheel(wheelAngle);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(carouselX,0,carouselZ);
    drawCarousel(carouselAngle);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(slideX,0,slideZ);
    drawMesh(slide.fixed);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(gardenX,0,0);
    drawMesh(garden.fixed);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(boothX,0,boothZ);
    drawMesh(booth.fixed);
    button(-0.79f,wheelOn,true);
    button(0.79f,carouselOn,false);
    glPopMatrix();
    glPopAttrib();
}
