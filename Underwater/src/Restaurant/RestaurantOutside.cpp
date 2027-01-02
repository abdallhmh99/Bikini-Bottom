#include "Common/Signs.h"
#include "Neighborhood/Neighborhood.h"
#include "Restaurant/Restaurant.h"

void beam(float x,float y,float z,float length,float width,float angle,Color color) {
    glPushMatrix();
    glTranslatef(x,y,z);
    glRotatef(angle,0,0,1);
    block(0,0,0,length,width,width,color);
    glPopMatrix();
}

// بقعة ظل بسيطة على الأرض.
void shadow(float x,float z,float rx,float rz) {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glColor4f(.12f,.09f,.16f,.19f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(x,.009f,z);
    for (int i=0;i<=24;i++) {
        float a=i*pi/12;
        glVertex3f(x+rx*cosf(a),.009f,z+rz*sinf(a));
    }
    glEnd();
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

void barrel(float x,float z,float scale) {
    glPushMatrix();
    glTranslatef(x,0,z);
    glScalef(scale,scale,scale);
    pole(0,0,0,.41f,.82f,oak);
    pole(0,.14f,0,.44f,.54f,oak);
    for (float y : {.09f,.62f}) pole(0,y,0,.455f,.09f,steel);
    pole(0,.808f,0,.38f,.024f,honey);
    glPopMatrix();
}


static void shellSign() {
    glPushMatrix();
    glTranslatef(signX,0,signZ);
    shadow(0,0,.59f,.32f);
    pole(0,-.04f,0,.135f,2.42f,oak);
    glTranslatef(0,2.82f,0);
    glScalef(.78f,.78f,.78f);
    // ألواح متجاورة بتدرج ارتفاعها كحافة الصدفة.
    for (int i=-3;i<=3;i++) {
        float h=3.17f-.15f*i*i;
        block(i*.56f,0,0,.57f,h,.42f,{233,195,142});
    }
    for (int i=-2;i<=2;i++)
        beam(i*.67f,1.25f-.11f*i*i,.21f,.31f,.075f,90-i*16.f,honey);
    drawName();
    glPopMatrix();
}

static void flags() {
    Color cloth[] = {white,gold,blue,white,gold};
    for (int i=-2;i<=2;i++) {
        float x=i*1.86f, y=3.91f+i*i*.171f;
        beam(x,y+.48f,5.44f,2.05f,.064f,10.f*i,cream);
        glPushMatrix();
        glTranslatef(x,y+.48f,5.45f);
        glRotatef(10.f*i,0,0,1);
        block(0,-.47f,0,1.36f,.94f,.045f,cloth[i+2]);
        if (i==-2) {
            block(0,-.47f,.03f,1.36f,.21f,.04f,tomato);
            block(0,-.47f,.04f,.21f,.94f,.04f,tomato);
        }
        if (i==-1) {
            glPushMatrix();
            glTranslatef(0,-.47f,.036f);
            glScalef(1,1,.1f);
            ball(0,0,0,.31f,navy);
            glPopMatrix();
        }
        if (i==0) {
            glColor3ub(255,250,226);
            glBegin(GL_TRIANGLES);
            glNormal3f(0,0,1);
            glVertex3f(-.68f,0,.03f); glVertex3f(.68f,-.94f,.03f); glVertex3f(-.68f,-.94f,.03f);
            glEnd();
        }
        if (i==1) for (float s : {-1.f,1.f}) block(s*.51f,-.47f,.031f,.34f,.94f,.04f,tomato);
        if (i==2) block(0,-.47f,.031f,1.36f,.43f,.04f,blue);
        glPopMatrix();
    }
}

void drawOutside(bool light) {
    shellSign();
    flags();
    for (float s : {-1.f,1.f}) {
        block(1.44f*s,3.05f,5.26f,.28f,.19f,.15f,light?cream:steel);
        drawReefProp("Coral",s*8.98f,5.86f,1.25f);
        drawReefProp("Kelp",s*9.85f,5.1f,1.28f);
        drawReefProp("Kelp",s*9.1f,-2,1.47f);
    }
    drawReefProp("Seashell",5.23f,8.29f,1);
    drawReefProp("Starfish",-7.7f,6.62f,1.2f);
}
