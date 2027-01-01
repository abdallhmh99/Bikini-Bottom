#include "Harbor.h"
#include "Model.h"
#include "Shapes.h"

static Model boat;
static constexpr float spacing = 3.6f;

void loadHarbor() {
    // نحمّل النموذج مرة واحدة ونرسمه في أربعة مواضع.
    loadModel(boat, "BoatCar");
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

void drawParking() {
    glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    // خطوط على الرمل مع ترك الجهة الأمامية مفتوحة نحو الطريق.
    for (int i=-2; i<=2; ++i)
        block(i*spacing,0.012f,0,0.115f,0.018f,5.7f,cream);
    block(0,0.012f,2.85f,4*spacing+0.115f,0.018f,0.115f,cream);

    for (int i=0; i<4; ++i) {
        glPushMatrix();
        glTranslatef((i-1.5f)*spacing,0,0);
        shadow();
        drawMesh(boat.fixed);
        glPopMatrix();
    }
    // نرسم الزجاج بعد الهياكل حتى تظهر المقاعد من خلفه.
    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE);
    for (int i=0; i<4; ++i) {
        glPushMatrix();
        glTranslatef((i-1.5f)*spacing,0,0);
        drawMesh(boat.glass,0.30f);
        glPopMatrix();
    }
    glPopAttrib();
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
