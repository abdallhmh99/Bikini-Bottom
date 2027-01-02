#include "Harbor/Harbor.h"
#include "Common/Shapes.h"

void Launch::start() {
    if (flying) return;
    seconds = 0;
    flying = true;
}

void Launch::update(float dt) {
    if (!flying) return;
    seconds = std::min(seconds + dt, duration);
    if (seconds >= duration) flying = false;
}

static constexpr Color white{246,249,242}, steel{78,116,145};

// أسطوانة بنصفي قطر مختلفين. عندما يصبح العلوي صفرًا نحصل على مخروط.
static void taper(float y, float bottom, float top, float height, Color c) {
    static GLUquadric* q = gluNewQuadric();
    glPushMatrix();
    glTranslatef(0,y,0);
    glRotatef(-90,1,0,0);
    glColor3ub(c.r,c.g,c.b);
    gluCylinder(q,bottom,top,height,32,1);
    glPopMatrix();
}

static void fin() {
    // نقطتان قرب جسم الصاروخ ونقطتان عند طرف الزعنفة.
    const float tip[][2] = {{0.54f,0.69f},{1.67f,0},{1.59f,1.04f},{0.64f,2.72f}};
    glBegin(GL_QUADS);
    glColor3ub(235,51,65);
    for (int side : {-1,1}) {
        glNormal3f(0,0,float(side));
        for (const auto& p : tip) glVertex3f(p[0],p[1],side*0.095f);
    }
    for (int i=0; i<4; ++i) {
        const float* a=tip[i];
        const float* b=tip[(i+1)%4];
        glNormal3f(b[1]-a[1],a[0]-b[0],0);
        glVertex3f(a[0],a[1],-0.095f);
        glVertex3f(b[0],b[1],-0.095f);
        glVertex3f(b[0],b[1], 0.095f);
        glVertex3f(a[0],a[1], 0.095f);
    }
    glEnd();
    // طرف الزعنفة.
    block(1.57f,0.59f,0,0.19f,0.97f,0.22f,red);
}

static void windowRing() {
    glPushMatrix();
    glTranslatef(0,5.48f,0.68f);
    glRotatef(90,1,0,0);
    pole(0,0,0,0.46f,0.15f,navy);
    pole(0,0.15f,0,0.404f,0.045f,gold);
    pole(0,0.195f,0,0.32f,0.02f,navy);
    pole(0,0.215f,0,0.274f,0.012f,aqua);
    for (int i=0; i<8; ++i)
        ball(0.36f*cosf(i*pi/4),0.20f,0.36f*sinf(i*pi/4),0.023f,cream);
    ball(-0.088f,0.225f,-0.104f,0.058f,white);
    glPopMatrix();
}

// رقم 07 على مقدمة الهيكل، مرسوم بخطوط بسيطة.
static void marking() {
    for (float y : {3.34f,3.86f})
        block(-0.18f,y,0.794f,0.26f,0.067f,0.029f,navy);
    block(-0.28f,3.60f,0.77f,0.065f,0.55f,0.09f,navy);
    block(-0.08f,3.60f,0.80f,0.065f,0.55f,0.028f,navy);
    block(0.19f,3.86f,0.79f,0.29f,0.067f,0.04f,navy);
    glPushMatrix();
    glTranslatef(0.20f,3.60f,0.79f);
    glRotatef(-21,0,0,1);
    block(0,0,0,0.066f,0.57f,0.05f,navy);
    glPopMatrix();
}

void drawRocket(bool flying, float time) {
    // المحرك، الجسم، ثم الرأس.
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glEnable(GL_NORMALIZE);
    taper(0.10f,0.5f,0.36f,0.52f,steel);
    pole(0,0.08f,0,0.51f,0.11f,navy);
    taper(0.56f,0.51f,0.8f,0.83f,white);
    pole(0,0.55f,0,0.54f,0.14f,navy);
    pole(0,1.39f,0,0.8f,5.1f,white);
    pole(0,1.41f,0,0.815f,0.38f,red);
    pole(0,1.87f,0,0.815f,0.08f,gold);
    pole(0,2.62f,0,0.815f,0.12f,navy);
    pole(0,4.43f,0,0.814f,0.09f,navy);
    pole(0,6.16f,0,0.818f,0.21f,gold);
    pole(0,6.37f,0,0.82f,0.15f,navy);
    taper(6.52f,0.82f,0.65f,0.81f,red);
    taper(7.33f,0.65f,0.57f,0.20f,red);
    taper(7.53f,0.57f,0,1.39f,red);
    ball(0,8.87f,0,0.065f,gold);
    // حلقتان من المسامير حول الهيكل.
    for (int i=0; i<12; ++i) {
        float a = i*pi/6;
        ball(0.817f*cosf(a),2.68f,0.817f*sinf(a),0.034f,steel);
        ball(0.817f*cosf(a),6.44f,0.817f*sinf(a),0.034f,steel);
    }
    for (int side : {-1,1}) {
        block(side*0.79f,3.73f,0,0.13f,3.1f,0.18f,navy);
        for (int i=0; i<3; ++i)
            block(side*0.797f,3.35f+i*0.22f,0,0.16f,0.067f,0.19f,gold);
    }
    marking();
    windowRing();
    glPushMatrix();
    glRotatef(45,0,1,0);
    for (int i=0; i<4; ++i) {
        fin();
        glRotatef(90,0,1,0);
    }
    glPopMatrix();
    if (flying) {
        glDisable(GL_LIGHTING);
        float length = 1.45f+0.18f*sinf(28*time);
        taper(0.1f-length,0,0.40f,length,gold);
        taper(-0.73f,0.23f,0.45f,0.84f,cream);
        // أثر الفقاعات تحت المحرك.
        for (int i=0; i<22; ++i) {
            float t=fmodf(time*1.55f+i/22.0f,1.0f);
            float r=0.35f+t*0.8f;
            ball(r*cosf(i*5),-0.32f-3.45f*t,r*sinf(i*5),0.103f*(1-t),{149,235,254});
        }
    }
    glPopAttrib();
}

void drawPlatform() {
    pole(0,-1.22f,0,2.85f,0.78f,navy);
    pole(0,-0.44f,0,2.83f,0.14f,aqua);
    pole(0,-0.30f,0,2.93f,0.24f,steel);
    pole(0,-0.06f,0,1.97f,0.03f,gold);
    pole(0,-0.03f,0,1.81f,0.03f,navy);
    glPushMatrix();
    for (int i=0; i<24; ++i) {
        glRotatef(15,0,1,0);
        block(2.39f,-0.035f,0,0.56f,0.05f,0.32f,i%2 ? gold : navy);
        if (i%3==0) {
            pole(2.8f,-0.07f,0,0.12f,0.20f,navy);
            ball(2.8f,0.14f,0,0.104f,cream);
        }
    }
    glPopMatrix();
    pole(0.8f,0,2.36f,0.09f,2.35f,steel);
    block(0.8f,2.31f,2.36f,0.66f,0.55f,0.46f,navy);
    block(0.8f,2.31f,2.11f,0.54f,0.42f,0.06f,cream);
}
