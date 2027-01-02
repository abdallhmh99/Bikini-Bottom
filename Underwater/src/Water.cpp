#include "World.h"
#include "Park.h"
#include "Harbor.h"
#include "Submarine.h"
#include "Restaurant.h"

// نكرر خمس بتلات حول المركز. نصف القطر يتغير مع الزاوية.
static void flower(float x, float y, float size) {
    for (int ring = 0; ring < 2; ++ring) {
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 100; ++i) {
            float a = i * 2 * pi / 100;
            float r = size * (ring == 0 ? 0.73f + 0.33f * cosf(5 * a) - 0.06f * cosf(10 * a) : 0.09f);
            glVertex2f(x + r * sinf(a), y - r * cosf(a));
        }
        glEnd();
    }
}

static void background(const Camera& camera, float aspect, float time, float depth,
                       const float water[]) {
    // خلفية ثنائية الأبعاد، يتغيّر مكان الأفق مع اتجاه النظر.
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-aspect / 2, aspect / 2, 1, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_FOG);
    float horizon = 0.36f + (camera.pitch + 18) / 54 + (camera.y - 14) / 86;
    float light = 1 - depth;
    if (horizon <= 0) return;
    glBegin(GL_QUADS);
    glColor3f(0.21f * light, 0.76f * light + 0.12f, 0.68f * light + 0.2f);
    glVertex2f(-aspect, 0); glVertex2f(aspect, 0);
    glColor3fv(water);
    glVertex2f(aspect, horizon); glVertex2f(-aspect, horizon);
    glEnd();

    // حزم ضوء خفيفة متحركة، أكثر شفافية عند الأطراف.
    for (int i = 0; i < 7; ++i) {
        float x = 0.25f + i * 0.092f + 0.03f * sinf(time * 0.5f + i);
        glBegin(GL_TRIANGLE_STRIP);
        for (int j = -1; j <= 1; ++j) {
            glColor4f(0.87f, 1, 0.89f, j == 0 ? 0.24f * light : 0);
            glVertex2f(x + j * 0.048f, 0);
            glColor4f(0.87f, 1, 0.89f, 0);
            glVertex2f(x - 0.28f + j * 0.08f, horizon);
        }
        glEnd();
    }
    // ثلاثة خطوط متموجة تمثل الضوء عند سطح الماء.
    for (int band = 0; band < 3; ++band) {
        glBegin(GL_TRIANGLE_STRIP);
        for (int i = -100; i <= 100; ++i) {
            float x = i * 0.025f;
            float y = 0.018f * band + 0.01f * sinf(15 * x + time + band);
            glColor4f(0.73f, 1, 1, 0.14f * light);
            glVertex2f(x, y);
            glColor4f(0.73f, 1, 1, 0);
            glVertex2f(x, y + 0.012f + 0.01f * sinf(23 * x - time + band));
        }
        glEnd();
    }
    glLineWidth(3);
    float offset = remainderf(camera.yaw, 90) / 50;
    for (int i = -1; i <= 1; ++i) {
        float x = 1.8f * i - offset;
        glColor4f(1, 0.95f, 0.57f, 0.57f * light);
        flower(x - 0.42f, horizon - 0.21f, 0.080f);
        glColor4f(0.04f, 0.56f, 0.43f, 0.52f * light);
        flower(x + 0.15f, horizon - 0.26f, 0.077f);
        glColor4f(0.47f, 0.28f, 0.71f, 0.51f * light);
        flower(x - 0.21f, horizon - 0.125f, 0.036f);
        flower(x + 0.57f, horizon - 0.14f, 0.069f);
    }
    glLineWidth(1);
}

static void seaweed(float x, float z, float size, float time) {
    glPushMatrix();
    glTranslatef(x, 0, z);
    glScalef(size, size, size);
    for (int blade = -1; blade <= 1; ++blade) {
        float tip = blade * 0.45f + 0.14f * sinf(time + blade);
        glBegin(GL_TRIANGLE_STRIP);
        glColor3ub(23, 112, 91);
        glVertex3f(blade * 0.12f - 0.06f, 0, 0);
        glVertex3f(blade * 0.12f + 0.06f, 0, 0);
        glColor3ub(76, 166, 63);
        glVertex3f(tip * 0.65f - 0.11f, 0.55f, 0.08f);
        glVertex3f(tip * 0.65f + 0.11f, 0.55f, 0.08f);
        glColor3ub(161, 215, 77);
        glVertex3f(tip, blade == 0 ? 1.3f : 1, 0);
        glEnd();
    }
    glPopMatrix();
}

static void bubbles(const Camera& camera, float x, float z, float time) {
    // فقاعات تصعد باستمرار وتبقى دائرتها مقابلة للكاميرا.
    float bottom = floorHeight(x, z);
    for (int i = 0; i < 12; ++i) {
        float h = fmodf(time * 1.4f + (i / 4) * 10 + (i % 4) * 0.94f + fabsf(x), 30);
        float r = (0.045f + 0.026f * (i % 4)) * (1 + h / 40);
        float opacity = std::min(1.0f, 30 - h);
        glPushMatrix();
        glTranslatef(x + 0.24f * sinf(h + time), bottom + h, z);
        glRotatef(-camera.yaw, 0, 1, 0);
        glRotatef(camera.pitch, 1, 0, 0);
        glBegin(GL_TRIANGLE_FAN);
        glColor4f(0.4f, 0.9f, 1, 0);
        glVertex2f(0, 0);
        glColor4f(0.4f, 0.9f, 1, 0.24f * opacity);
        for (int k = 0; k <= 20; ++k)
            glVertex2f(r * cosf(k * pi / 10), r * sinf(k * pi / 10));
        glEnd();
        glBegin(GL_LINE_LOOP);
        for (int k = 0; k < 20; ++k) {
            float a = k * 2 * pi / 20;
            glColor4f(0.82f, 1, 1, (0.64f + 0.3f * sinf(a)) * opacity);
            glVertex2f(r * cosf(a), r * sinf(a));
        }
        glEnd();
        glBegin(GL_TRIANGLES);
        glColor4f(1, 1, 1, opacity);
        glVertex2f(-r * 0.72f, r * 0.22f);
        glVertex2f(-r * 0.36f, r * 0.53f);
        glVertex2f(-r * 0.25f, r * 0.78f);
        glEnd();
        glPopMatrix();
    }
}

void drawScene(const Camera& camera, int width, int height, float time) {
    if (width <= 0 || height <= 0) return;
    float aspect = float(width) / height;
    float depth = std::clamp(-camera.y / 16, 0.0f, 1.0f);
    float water[] = {0.10f - 0.08f * depth, 0.61f - 0.50f * depth,
                     0.76f - 0.51f * depth, 1};
    glViewport(0, 0, width, height);
    glClearColor(water[0], water[1], water[2], 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
    background(camera, aspect, time, depth, water);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // وسّع مدى الرؤية بالتدريج عند الابتعاد عن المدينة في المنظر العام.
    float overview = std::clamp((camera.z - 40) / 22, 0.0f, 1.0f) * (1 - depth);
    float fogEnd = 86 - 60 * depth + 15 * overview;
    // حافظ على عرض المشهد عند تضييق النافذة حتى لا تُقصّ بيوت اليسار.
    float viewAngle = 52;
    if (aspect < 16.0f/9)
        viewAngle = 2 * atanf(tanf(26 * pi / 180) * (16.0f/9) / aspect) * 180 / pi;
    gluPerspective(viewAngle, aspect, 0.15, fogEnd);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    camera.apply();
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_LINEAR);
    glFogfv(GL_FOG_COLOR, water);
    glFogf(GL_FOG_START, 37 - 35 * depth + 15 * overview);
    glFogf(GL_FOG_END, fogEnd);

    glDisable(GL_BLEND);
    drawTerrain(time);
    bool inside=inRestaurant(camera.x,camera.z);
    if (!inside) drawRestaurant(camera);
    seaweed(-12, 20, 1.3f, time);
    seaweed(-46, -14, 2.4f, time);
    seaweed(32, -16, 2.8f, time);
    drawPark();
    drawHarbor(time);
    drawNeighborhood();
    // من الداخل يجب أن يظهر باقي المدينة خلف الزجاج الشفاف.
    if (inside) drawRestaurant(camera);
    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE);
    bubbles(camera, -36, 4, time);
    bubbles(camera, 32, 0, time);
    bubbles(camera, 7, trenchCenter(7), time);
    bubbles(camera, -6, trenchCenter(-6)-1.65f, time);
    bubbles(camera, 46, farTrench(46), time);
    glDepthMask(GL_TRUE);
    if (sub.aboard) drawCabin();
}
