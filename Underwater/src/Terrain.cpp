#include "World.h"

static float waveTime;

// خطا منتصف الخندقين. نترك بينهما مساحة مستوية للمدينة.
float trenchCenter(float x) {
    return 23.5f - 0.36f * std::clamp(x, -36.0f, 36.0f)
           + 0.65f * sinf(x * 0.6f) + 0.35f * sinf(x * 1.6f);
}

float farTrench(float x) {
    return std::clamp(1.5f * x - 96, -80.0f, -21.5f) + sinf(x * 0.55f);
}

// مقطع من قاع الخندق إلى حافته. نرسمه على الجانبين.
struct Layer {
    float distance, height;
    int red, green, blue;
};
static const Layer layers[] = {
    {0,    -17,     5,  26,  66},
    {2,    -16,     7,  43,  90},
    {3.4f,  -7,     7,  77, 122},
    {3.7f,  -4,    12, 100, 135},
    {4.6f,  -3.6f, 25, 125, 146},
    {5.7f,  -0.4f, 41, 154, 155},
    {6,      0,   190, 165, 102}
};

static float dunes(float x, float z) {
    float amount = std::clamp((-z - 23) / 20, 0.0f, 1.0f);
    return amount * (1.3f * sinf(x * 0.21f) + 0.8f * cosf(z * 0.5f + x * 0.1f));
}

struct Rock { float x, z, size; };
static const Rock rocks[] = {
    {-14.5f, 20, 1.7f}, {-16.2f, 21.4f, 0.9f}, {-10, 20, 0.55f},
    {-44, -19, 5.7f}, {-37, -19, 2.8f}, {30, -19, 4.6f},
    {24, -18, 2.4f}, {27, -16, 1.7f}, {36, -17, 1.5f},
    {-34, -33, 3.8f}, {-21, -35, 3}, {17, -34, 2.8f},
    {-53, 10, 3.5f}, {47, 1, 2.8f}, {9, 36, 2.5f}, {-20, 46, 4},
    {6, trenchCenter(6) + 1.15f, 0.9f}, {8, trenchCenter(8) - 1.1f, 0.7f},
    {14, trenchCenter(14) - 1, 1.05f}, {44, farTrench(44) + 0.6f, 0.6f}
};

static float ground(float x, float z) {
    // يصل الرسم بين كل عمودين بخط مستقيم. نحسب موضع الخندق بالطريقة نفسها.
    float left = 2 * floorf(x / 2);
    float part = (x - left) / 2;
    float nearZ = (1 - part) * trenchCenter(left) + part * trenchCenter(left + 2);
    float farZ = (1 - part) * farTrench(left) + part * farTrench(left + 2);
    float d = std::min(fabsf(z - nearZ), fabsf(z - farZ));
    float y = dunes(x, z);
    // تقدير ارتفاع الجدار بين مستويين من المقطع نفسه.
    for (int i = 1; i < 7; ++i) {
        Layer a = layers[i - 1], b = layers[i];
        if (d < b.distance) {
            float t = (d - a.distance) / (b.distance - a.distance);
            return y + a.height + t * (b.height - a.height);
        }
    }
    return y;
}

float floorHeight(float x, float z) {
    float y = ground(x, z);
    for (Rock r : rocks) {
        float dx = x - r.x, dz = z - r.z;
        if (dx * dx + dz * dz < r.size * r.size)
            y = std::max(y, ground(r.x, r.z) + r.size);
    }
    return y;
}

static void sandVertex(float x, float z) {
    float y = dunes(x, z);
    // بقع ضوئية تتحرك على الرمل مع تموّج الماء.
    float wave = sinf(x * 0.8f + z * 1.2f + waveTime) + cosf(z * 1.7f - waveTime);
    float light = 0.04f * y + 0.14f * std::max(0.0f, wave - 0.9f);
    glColor3f(0.97f + light, 0.86f + light, 0.61f + light);
    glTexCoord2f(x / 2, z / 2);
    glVertex3f(x, y, z);
}

// كل شريط يصل بين عمودين متجاورين من الرمل.
static void sandStrip(float x, float start, float end, float nextStart, float nextEnd) {
    glBegin(GL_TRIANGLE_STRIP);
    for (int i = 0; i <= 64; ++i) {
        float t = i / 64.0f;
        sandVertex(x, start + (end - start) * t);
        sandVertex(x + 2, nextStart + (nextEnd - nextStart) * t);
    }
    glEnd();
}

static void trenchStrip(float x, float center, float nextCenter) {
    for (int side : {-1, 1}) {
        float shade = 0.90f + 0.10f * sinf(2.2f * x + side);
        glBegin(GL_TRIANGLE_STRIP);
        for (Layer layer : layers) {
            float z = center + side * layer.distance;
            float nextZ = nextCenter + side * layer.distance;
            glColor3f(shade * layer.red / 255, shade * layer.green / 255, shade * layer.blue / 255);
            glVertex3f(x, dunes(x, z) + layer.height, z);
            shade = 0.91f + 0.09f * cosf(x + 3 * layer.height);
            glColor3f(shade * layer.red / 255, shade * layer.green / 255, shade * layer.blue / 255);
            glVertex3f(x + 2, dunes(x + 2, nextZ) + layer.height, nextZ);
        }
        glEnd();
    }
}

static void drawRoads() {
    // الطرق شرائط رمادية مرتفعة قليلاً لتجنب تداخلها مع الرمل.
    glColor3ub(77, 100, 118);
    struct Point { float x, z; };
    const Point path[] = {{-72,-11}, {-42,-6}, {-28,-9}, {-7,-5},
                          {14,-6.5f}, {28,-5.5f}, {62,-12}};
    glBegin(GL_QUAD_STRIP);
    for (Point p : path) {
        glVertex3f(p.x, 0.04f, p.z - 1);
        glVertex3f(p.x, 0.04f, p.z + 1);
    }
    glEnd();
    glBegin(GL_QUAD_STRIP);
    glVertex3f(-40, 0.04f, 17); glVertex3f(-40, 0.04f, 19);
    glVertex3f(-18, 0.04f, 15); glVertex3f(-16, 0.04f, 17);
    glVertex3f(-8.5f, 0.04f, -5); glVertex3f(-6, 0.04f, -5);
    glEnd();
    glBegin(GL_QUADS);
    glVertex3f(-24, 0.04f, 4.5f); glVertex3f(-24, 0.04f, 6.3f);
    glVertex3f(-13, 0.04f, 8.8f); glVertex3f(-13, 0.04f, 7);
    glEnd();
}

static void drawRock(Rock r) {
    glPushMatrix();
    float base = ground(r.x, r.z);
    glTranslatef(r.x, base, r.z);
    glScalef(r.size, r.size, r.size);
    // ظل خفيف أسفل الصخرة على الجزء المستوي من الرمل.
    if (base == 0) {
        glEnable(GL_BLEND);
        glDepthMask(GL_FALSE);
        glBegin(GL_TRIANGLE_FAN);
        glColor4f(0.08f, 0.23f, 0.27f, 0.58f);
        glVertex3f(-0.28f, 0.014f, 0);
        glColor4f(0.08f, 0.23f, 0.27f, 0);
        for (int i = 0; i <= 16; ++i)
            glVertex3f(-0.28f + 1.6f * cosf(i * pi / 8), 0.014f, 1.1f * sinf(i * pi / 8));
        glEnd();
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }
    float light = base < -5 ? 0.42f : 1;
    glRotatef(r.x * 17, 0, 1, 0);
    // سبعة أوجه مائلة وقمة صغيرة لكل صخرة.
    for (int i = 0; i < 7; ++i) {
        float a = i * 2 * pi / 7, b = (i + 1) * 2 * pi / 7;
        float shade = 0.12f * cosf(a + r.x);
        glBegin(GL_QUADS);
        glColor3f((0.32f + shade) * light, (0.39f + shade) * light, (0.54f + shade) * light);
        glVertex3f(cosf(a), -0.15f, sinf(a));
        glVertex3f(cosf(b), -0.15f, sinf(b));
        glVertex3f(0.53f * cosf(b), 0.7f, 0.53f * sinf(b));
        glVertex3f(0.53f * cosf(a), 0.7f, 0.53f * sinf(a));
        glEnd();
        glBegin(GL_TRIANGLES);
        glColor3f((0.56f + shade) * light, (0.60f + shade) * light, (0.72f + shade) * light);
        glVertex3f(0.53f * cosf(a), 0.7f, 0.53f * sinf(a));
        glVertex3f(0.53f * cosf(b), 0.7f, 0.53f * sinf(b));
        glVertex3f(0.12f, 0.95f, -0.08f);
        glEnd();
    }
    glPopMatrix();
}

void drawTerrain(float time) {
    waveTime = time * 0.7f;
    // خامة صغيرة مولّدة محليًا حتى يبقى التشغيل مستقلاً عن مسار الملفات.
    static GLuint sand = 0;
    if (!sand) {
        GLubyte grain[64][64];
        for (int i = 0; i < 64; ++i)
            for (int j = 0; j < 64; ++j)
                grain[i][j] = (i == 0 || j == 0) ? 239 : 249 + rand() % 7;
        glGenTextures(1, &sand);
        glBindTexture(GL_TEXTURE_2D, sand);
        gluBuild2DMipmaps(GL_TEXTURE_2D, 1, 64, 64, GL_LUMINANCE, GL_UNSIGNED_BYTE, grain);
    }
    glBindTexture(GL_TEXTURE_2D, sand);
    glEnable(GL_TEXTURE_2D);
    for (int x = -150; x < 150; x += 2) {
        float a = farTrench(x), b = farTrench(x + 2);
        float c = trenchCenter(x), d = trenchCenter(x + 2);
        sandStrip(x, -150, a - 6, -150, b - 6);
        sandStrip(x, a + 6, c - 6, b + 6, d - 6);
        sandStrip(x, c + 6, 150, d + 6, 150);
    }
    glDisable(GL_TEXTURE_2D);
    glShadeModel(GL_FLAT);
    for (int x = -150; x < 150; x += 2) {
        trenchStrip(x, farTrench(x), farTrench(x + 2));
        trenchStrip(x, trenchCenter(x), trenchCenter(x + 2));
    }
    glShadeModel(GL_SMOOTH);
    drawRoads();
    for (Rock r : rocks) drawRock(r);
}
