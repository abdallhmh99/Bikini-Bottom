#include "AmusementPark/Park.h"
#include "Common/Shapes.h"

static void cabin(Color c) {
    block(0,-0.54f,0,1.08f,0.42f,0.85f,c);
    block(0,-0.32f,0,1.12f,0.07f,0.9f,cream);
    for (float x : {-0.44f,0.44f})
        for (float z : {-0.32f,0.32f})
            pole(x,-0.32f,z,0.035f,0.59f,navy);
    block(0,0.27f,0,1.18f,0.13f,0.98f,c);
    ball(0,0.38f,0,0.1f,gold);
}

void drawWheel(float angle) {
    block(0,0.2f,0,5.3f,0.3f,3.5f,navy);
    block(0,0.38f,0,5.1f,0.1f,3.3f,aqua);
    glPushMatrix();
    glTranslatef(0,5.55f,0);
    for (float z : {-1.23f,1.23f}) {
        for (int side : {-1,1}) {
            glPushMatrix();
            glRotatef(side*21,0,0,1);
            block(0,-2.75f,z,0.29f,5.65f,0.32f,navy);
            glPopMatrix();
        }
        ball(0,0,z,0.52f,red);
        ball(0,0,z*1.3f,0.33f,gold);
    }
    block(0,0,0,0.38f,0.38f,2.6f,navy);
    // نبني المحيط بقطع قصيرة والأذرع بزاوية 30 درجة.
    for (int i=0; i<48; i++) {
        glPushMatrix();
        // لكل جزء زاوية ثابتة نضيف إليها دوران العجلة مع الزمن.
        float partAngle = angle + i * (360.0f / 48);
        bool hasSeat = (i % 4 == 0);
        glRotatef(partAngle,0,0,1);
        for (float z : {-0.65f,0.65f}) {
            block(0,4.24f,z,0.58f,0.14f,0.14f,aqua);
            block(0,3.83f,z,0.52f,0.08f,0.08f,cream);
            if (hasSeat) block(0,2.1f,z,0.11f,4.2f,0.12f,navy);
            else ball(0,4.24f,z+0.07f,0.086f,gold);
        }
        if (hasSeat) {
            block(0,4.24f,0,0.11f,0.11f,1.4f,gold);
            glTranslatef(0,4.24f,0);
            // نعكس دوران العجلة كي يبقى المقعد مستقيمًا.
            glRotatef(-partAngle,0,0,1);
            cabin(seats[(i/4)%4]);
        }
        glPopMatrix();
    }
    glPopMatrix();
}
