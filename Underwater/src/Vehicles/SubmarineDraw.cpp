#include "Vehicles/Submarine.h"
#include "Common/Shapes.h"

static constexpr Color yellow{255,188,27}, glass{60,209,222}, metal{74,109,128};

static void oval(float x,float y,float z,float w,float h,float d,Color color) {
    glPushMatrix();
    glTranslatef(x,y,z);
    glScalef(w,h,d);
    ball(0,0,0,1,color);
    glPopMatrix();
}

// نافذة دائرية بإطار وصواميل حول الزجاج.
static void windowRing() {
    oval(0,0,0,.86f,.86f,.21f,navy);
    oval(0,0,-.095f,.71f,.71f,.26f,glass);
    oval(-.22f,.28f,-.32f,.15f,.07f,.03f,cream);
    for (int i=0;i<8;i++) {
        float a=i*pi/4;
        ball(.767f*cosf(a),.767f*sinf(a),-.1f,.04f,cream);
    }
}

void Submarine::draw() const {
    glPushMatrix();
    glTranslatef(x,y,z);
    glRotatef(-yaw,0,1,0);
    oval(0,0,0,1.18f,1.13f,2.03f,yellow);
    glPushMatrix();
    glTranslatef(0,0,-1.79f);
    windowRing();
    glPopMatrix();
    for (float s : {-1.f,1.f}) {
        glPushMatrix();
        glTranslatef(s*1.12f,.08f,.18f);
        glRotatef(-s*90,0,1,0);
        glScalef(.56f,.56f,.56f);
        windowRing();
        glPopMatrix();
        block(.68f*s,-1.32f,0,.16f,.16f,2.22f,navy);
        for (float end : {-.71f,.71f}) pole(.68f*s,-1.32f,end,.082f,.7f,metal);
        ball(.72f*s,-.52f,-1.26f,.185f,cream);
    }
    // المنظار والمروحة الخلفية.
    pole(0,.98f,0,.42f,.29f,navy);
    pole(0,1.26f,0,.11f,.44f,metal);
    block(0,1.67f,-.14f,.23f,.22f,.46f,metal);
    block(0,1.67f,-.39f,.19f,.18f,.06f,glass);
    oval(0,0,1.92f,.32f,.32f,.34f,navy);
    for (int i=0;i<3;i++) {
        glRotatef(120,0,0,1);
        oval(0,.44f,2.13f,.15f,.37f,.08f,red);
    }
    glPopMatrix();
}

// نرسم المقصورة أمام الكاميرا، بعد المدينة، حتى تبقى العدادات في مكانها.
void drawCabin() {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_FOG);
    glDisable(GL_LIGHTING);
    glPushMatrix();
    glLoadIdentity();
    // إطار النافذة البيضوي.
    for (int i=0;i<40;i++) {
        float a=i*2*pi/40;
        glPushMatrix();
        glScalef(1.66f,1,1);
        glRotatef(a*180/pi,0,0,1);
        block(0,.76f,-1,.21f,.68f,.035f,navy);
        block(0,.437f,-.98f,.094f,.026f,.025f,yellow);
        if (i%2==0) ball(0,.476f,-.96f,.011f,metal);
        glPopMatrix();
    }
    block(0,-.468f,-1,1.8f,.205f,.11f,navy);
    block(0,-.368f,-1,1.79f,.014f,.11f,metal);
    // مؤشر الارتفاع يتحرك بين قاع الخندق وأعلى نقطة للغواصة.
    oval(0,-.343f,-.89f,.092f,.092f,.014f,yellow);
    oval(0,-.343f,-.87f,.08f,.08f,.012f,cream);
    for (int i=-4;i<=4;i++) {
        float a=i*pi/9;
        ball(.061f*sinf(a),-.343f+.061f*cosf(a),-.85f,.004f,navy);
    }
    glPushMatrix();
    glTranslatef(0,-.343f,-.85f);
    glRotatef(80-(sub.y+16)*4,0,0,1);
    block(0,.031f,0,.006f,.062f,.004f,red);
    ball(0,0,0,.009f,navy);
    glPopMatrix();
    for (int i=0;i<5;i++) {
        block(-.26f+i*.03f,-.34f,-.88f,.019f,.045f,.014f,sub.speed>i?aqua:metal);
        ball(.15f+i*.032f,-.344f,-.88f,.011f,i==0?red:gold);
    }
    glPopMatrix();
    glPopAttrib();
}
