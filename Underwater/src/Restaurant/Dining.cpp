#include "Common/Signs.h"
#include "Restaurant/Restaurant.h"

void porthole(float x,float y,float z,float r) {
    glPushMatrix();
    glTranslatef(x,y,z);
    glScalef(r,r,r);
    glRotatef(90,1,0,0);
    pole(0,0,0,1,.16f,steel);
    pole(0,.16f,0,.76f,.012f,{81,192,214});
    for (int i=0;i<8;i++) {
        float a=i*pi/4;
        ball(.88f*cosf(a),.17f,.88f*sinf(a),.033f,navy);
    }
    glPopMatrix();
}

static void table(TablePosition p) {
    glPushMatrix();
    glTranslatef(p.x,0,p.z);
    shadow(0,0,.92f,.79f);
    pole(0,0,0,.34f,.07f,navy);
    pole(0,.06f,0,.14f,.72f,navy);
    pole(0,.76f,0,.78f,.14f,{145,60,38});
    pole(0,.898f,0,.63f,.009f,{248,201,99});
    for (int i=0;i<3;i++) {
        glPushMatrix();
        glRotatef(120.0f*i,0,1,0);
        glTranslatef(0,0,1.14f);
        shadow(0,0,.43f,.38f);
        barrel(0,0,.66f);
        glPopMatrix();
    }
    glPopMatrix();
}

// نصل بين مستطيل صغير وآخر أعرض لتشكيل جزء مائل من القارب.
static void hull(float y,float top,Color c) {
    float w=1.12f+.88f*y, t=1.12f+.88f*top;
    glColor3ub(c.r,c.g,c.b);
    glBegin(GL_QUADS);
    for (float s : {-1.f,1.f}) {
        glNormal3f(0,0,s);
        glVertex3f(-w,y,s*.45f); glVertex3f(w,y,s*.45f);
        glVertex3f(t,top,s*.45f); glVertex3f(-t,top,s*.45f);
        glNormal3f(s,-.88f,0);
        glVertex3f(s*w,y,-.45f); glVertex3f(s*w,y,.45f);
        glVertex3f(s*t,top,.45f); glVertex3f(s*t,top,-.45f);
    }
    glEnd();
}

static void cashier() {
    // يتسع القارب من القاعدة إلى الحافة.
    shadow(0,0,1.93f,.61f);
    hull(0,.24f,tomato);
    hull(.24f,.34f,navy);
    hull(.34f,.97f,white);
    block(0,.92f,0,3.77f,.08f,.86f,honey);
    for (float s : {-1.f,1.f}) {
        block(0,1,s*.424f,4,.14f,.14f,white);
        block(s*1.93f,1,0,.14f,.14f,.9f,white);
    }
    block(.93f,1,0,1,.14f,.82f,white);
    // آلة ثابتة بشاشة وأزرار فقط.
    block(.93f,1.19f,0,.66f,.24f,.48f,navy);
    block(.93f,1.44f,-.1f,.57f,.32f,.11f,steel);
    block(.93f,1.44f,-.037f,.48f,.2f,.025f,aqua);
    for (int i=0;i<4;i++)
        block(.80f+.09f*i,1.44f,-.02f,.043f,.11f,.02f,navy);
    for (int i=0;i<4;i++)
        block(.74f+i*.13f,1.33f,.12f,.09f,.05f,.09f,i==3?red:white);
}


static void nauticalDecor() {
    // الدفة فوق نافذة الطلبات.
    for (int i=0;i<16;i++) {
        float a=i*pi/8;
        beam(.45f*cosf(a),3.14f+.45f*sinf(a),-1,.19f,.09f,90+22.5f*i,oak);
        if (i<4) beam(0,3.14f,-1,1.38f,.075f,45.f*i,oak);
    }
    ball(0,3.14f,-.98f,.15f,honey);
    // المرساة بجوار النافذة.
    block(2.46f,1.82f,-1,.091f,1.27f,.1f,steel);
    block(2.46f,2.12f,-1,.83f,.09f,.1f,steel);
    for (int i=-4;i<=4;i++) {
        float a=i*pi/11;
        beam(2.46f+.58f*sinf(a),1.79f-.58f*cosf(a),-1,.19f,.09f,180.f*i/11,steel);
    }
    for (int i=0;i<10;i++) {
        float a=i*pi/5;
        beam(2.46f+.14f*cosf(a),2.55f+.14f*sinf(a),-1,.107f,.062f,90+36.f*i,steel);
    }
}

void drawDining(bool light) {
    for (TablePosition p : tables) table(p);
    cashier();
    drawMenu();
    nauticalDecor();
    for (float x : {-3.7f,3.7f}) {
        pole(x,3.24f,2,.026f,4.2f,navy);
        pole(x,3.16f,2,.28f,.14f,steel);
        if (light) glDisable(GL_LIGHTING);
        ball(x,3.12f,2,.15f,light?white:steel);
        glEnable(GL_LIGHTING);
    }
}
