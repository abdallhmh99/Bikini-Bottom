#include "Neighborhood/Neighborhood.h"
#include "Common/Collision.h"
#include "Common/Model.h"
#include <cstring>

// المنازل تواجه اتجاه Z الموجب. إحداثيات المفصل من Pivots.json.
// مركز الأناناس هو مرجع الحي. بتغييره تنتقل البيوت والملحقات والممرات معًا.
static constexpr float streetX = -41.5f;
static constexpr float streetZ = 6.0f;
static constexpr float baseY = 0.045f;
struct House {
    float x;
    Point3 hinge;
    bool dome;
    Model model;
    bool open = false, lamp = true;
    float angle = 0;
};

static House houses[] = {
    {streetX,          {-0.767f,0,3.79f}, false, {}},
    {streetX + 11.28f, {-0.767f,0,3.23f}, false, {}},
    {streetX + 20.2f,  {0,0,-rockRadius}, true,  {}}
};

struct Prop {
    const char* name;
    float x, z;
    Model model = {};
};

static Prop props[] = {
    {"Mailbox", 2.51f,4.46f}, {"StreetLamp",5.14f,3.33f},
    {"Seashell",-2.4f,3.96f}, {"Coral",8,3.72f},
    {"Starfish",9.47f,4.38f}, {"Kelp",14.6f,3.75f},
    {"Kelp",23.85f,3.1f}
};
static Model stone;

void loadNeighborhood() {
    loadModel(houses[0].model, "Pineapple");
    loadModel(houses[1].model, "StoneHead");
    buildRockHouse(houses[2].model);
    for (Prop& p : props) loadModel(p.model, p.name);
    loadModel(stone, "SteppingStone_1");
}

void neighborhoodView(Camera& camera, int key) {
    camera = Camera{};
    if (key == '5') {
        camera.x = streetX + 10;
        camera.y = 7.6f;
        camera.z = streetZ + 23;
        camera.pitch = -12;
    } else {
        const House& h = houses[key-'6'];
        camera.x = h.x;
        camera.y = 1.6f;
        camera.z = streetZ + (h.dome ? rockRadius : h.hinge.z) + 2.45f;
        camera.pitch = h.dome ? -9 : -6;
    }
}

static Point3 localPoint(const House& h, float x, float y, float z) {
    return {x-h.x, y-baseY, z-streetZ};
}

void interact(const Camera& camera, int key) {
    if (camera.orbit) return;
    for (House& h : houses) {
        Point3 p = localPoint(h, camera.x, camera.y, camera.z);
        if (p.y > 3) continue;
        if (key == 'L' && !h.dome && fabsf(p.x) < 3.5f && fabsf(p.z) < 6.5f)
            h.lamp = !h.lamp;
        if (key == 'F') {
            float dz = p.z - (h.dome ? rockRadius : h.hinge.z);
            if (p.x*p.x + dz*dz <= 9) h.open = !h.open;
        }
    }
}

// ندير نقطة الاختبار بعكس دوران الباب لنتحقق من اصطدامها بالمجسم الأصلي.
static Point3 beforeRotation(const House& h, Point3 p, float angle) {
    Point3 v = p - h.hinge;
    float a = angle * pi / 180;
    float c = cosf(a), s = sinf(a);
    if (h.dome)
        return {p.x, c*v.y - s*v.z, h.hinge.z + s*v.y + c*v.z};
    return {h.hinge.x + c*v.x + s*v.z, p.y, h.hinge.z - s*v.x + c*v.z};
}

// عدة نقاط من مستوى العينين إلى القدمين لتجنب اختراق الأثاث المنخفض.
static bool touchesHouse(const House& h, Point3 p, float angle, bool movingOnly) {
    if (fabsf(p.x) > 5 || fabsf(p.z) > 9 || p.y > 12) return false;
    for (int i = 0; i < 5 && p.y >= 0.27f; ++i, p.y -= 0.32f) {
        if (touchesMesh(h.model.moving, beforeRotation(h,p,angle))) return true;
        if (!movingOnly && (touchesMesh(h.model.fixed,p) || touchesMesh(h.model.glass,p)))
            return true;
    }
    return false;
}

bool inNeighborhood(float x, float z) {
    return x >= streetX - 6 && x <= streetX + 26 && fabsf(z - streetZ) <= 9;
}

bool blockedByNeighborhood(float x, float y, float z) {
    if (!inNeighborhood(x,z)) return false;
    for (const House& h : houses)
        if (touchesHouse(h,localPoint(h,x,y,z),h.angle,false)) return true;
    x -= streetX;
    z -= streetZ;
    float bottom = std::max(0.27f,y-1.5f);
    for (const Prop& p : props) {
        if (fabsf(x-p.x) > 1.5f || fabsf(z-p.z) > 1) continue;
        if (hitsMeshVertical(p.model.fixed,{x-p.x,y-baseY,z-p.z},bottom)) return true;
    }
    return false;
}

void updateDoors(float dt, const Camera& camera) {
    for (House& h : houses) {
        // القبة أثقل، لذلك نرفعها ببطء وبزاوية أصغر من الباب العادي.
        float target = 0;
        if (h.open) target = h.dome ? 76.0f : 100.0f;
        if (target == h.angle) continue;
        float step = dt * (h.dome ? 50 : 115);
        float next = h.angle + std::clamp(target-h.angle, -step, step);
        Point3 p = localPoint(h,camera.x,camera.y,camera.z);
        // يتوقف الباب عندما يقف الزائر في مساره.
        if (camera.orbit || !touchesHouse(h,p,next,true)) h.angle = next;
    }
}

static void drawHouse(const House& h) {
    glPushMatrix();
    glTranslatef(h.x, baseY, streetZ);
    if (h.lamp && !h.dome) {
        GLfloat bulb[] = {-0.99f, 1.6f, -2.75f, 1};
        if (&h == &houses[1]) {
            bulb[0] = -2.2f;
            bulb[2] = -2.29f;
        }
        GLfloat warm[] = {1,0.78f,0.48f,1};
        glLightfv(GL_LIGHT1, GL_POSITION, bulb);
        glLightfv(GL_LIGHT1, GL_DIFFUSE, warm);
        glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.19f);
        glEnable(GL_LIGHT1);
    }
    drawMesh(h.model.fixed);
    glTranslatef(h.hinge.x, 0, h.hinge.z);
    if (h.dome) glRotatef(-h.angle, 1,0,0);
    else glRotatef(-h.angle, 0,1,0);
    glTranslatef(-h.hinge.x, 0, -h.hinge.z);
    drawMesh(h.model.moving);
    glDisable(GL_LIGHT1);
    glPopMatrix();
}

static void place(const Model& model, float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x,y,z);
    drawMesh(model.fixed);
    glPopMatrix();
}

// نستعمل النسخة المحمّلة للحي بدل تحميل نفس النموذج مرة أخرى.
void drawReefProp(const char* name,float x,float z,float size) {
    for (const Prop& p : props) {
        if (std::strcmp(name,p.name)!=0) continue;
        glPushMatrix();
        glTranslatef(x,-.045f,z);
        glScalef(size,size,size);
        drawMesh(p.model.fixed);
        glPopMatrix();
        return;
    }
}

// ظل ناعم على الرمل، يتحرك إلى الخلف عندما ترتفع الصخرة.
static void groundShadow(const House& h) {
    float r = h.dome ? rockRadius : 4.3f;
    float centerZ = streetZ - (h.dome ? h.angle * 0.036f : 0);
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(0.06f,0.12f,0.2f,0.54f);
    glVertex3f(h.x + 0.55f,0.016f,centerZ);
    glColor4f(0.06f,0.12f,0.2f,0);
    for (int i = 0; i <= 24; ++i) {
        float a = i * pi / 12;
        glVertex3f(h.x + 0.55f + r*1.35f*cosf(a),0.016f,centerZ + r*1.15f*sinf(a));
    }
    glEnd();
}

void drawNeighborhood() {
    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE);
    for (const House& h : houses) groundShadow(h);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    GLfloat sky[] = {0.52f,0.56f,0.61f,1};
    GLfloat sun[] = {0.56f,0.51f,0.43f,1};
    GLfloat direction[] = {-0.4f,0.8f,0.55f,0};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, sky);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, sun);
    glLightfv(GL_LIGHT0, GL_POSITION, direction);
    for (const House& h : houses) {
        drawHouse(h);
        for (int i = 0; i < 5; ++i)
            place(stone, h.x + (i%2 ? 0.09f : -0.09f), 0, streetZ + 5 + 0.68f*i);
    }
    for (const Prop& p : props) place(p.model,streetX+p.x,0,streetZ+p.z);
    glDisable(GL_COLOR_MATERIAL);
    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHTING);

    // نرسم الزجاج بعد الأثاث والجدران حتى تظهر التفاصيل خلفه.
    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE);
    for (const House& h : houses) {
        glPushMatrix();
        glTranslatef(h.x,baseY,streetZ);
        drawMesh(h.model.glass,0.30f);
        glPopMatrix();
    }
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}
