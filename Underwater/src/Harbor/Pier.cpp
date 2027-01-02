#include "Common/Signs.h"
#include "Harbor/Harbor.h"
#include "Common/Collision.h"
#include "Common/Shapes.h"

static constexpr Color timber{151,82,43}, plank{209,137,74}, teal{20,122,132};
static constexpr float edges[]={-7.2f,-3.6f,0,3.6f,7.2f,12.9f};

static void post(float x,float z) {
    pole(x,0,z,.16f,1.16f,timber);
    pole(x,.72f,z,.17f,.24f,cream);
    pole(x,1.1f,z,.18f,.12f,teal);
}

static void lifeRing(float x) {
    for (int i=0;i<16;i++) {
        glPushMatrix();
        glTranslatef(x,1.66f,3.61f);
        glRotatef(i*22.5f,0,0,1);
        block(0,.49f,0,.235f,.21f,.2f,i%4<2?red:cream);
        glPopMatrix();
    }
}

void drawParking() {
    // الممر الخلفي يصل أرصفة القوارب بمرسى الغواصة.
    block(2.85f,.09f,3.52f,20.54f,.18f,1.54f,timber);
    for (int i=0;i<41;i++)
        block(-7.15f+i*.5f,.206f,3.52f,.482f,.08f,1.55f,i%2?plank:Color{191,118,64});
    for (float x : edges) {
        block(x,.08f,.16f,.53f,.16f,5.2f,timber);
        for (int i=0;i<13;i++)
            block(x,.166f,-2.24f+i*.4f,.56f,.08f,.38f,plank);
        post(x,-2.36f);
        post(x,4.04f);
    }
    for (float x : {-3.6f,3.6f}) {
        pole(x,.2f,3.98f,.155f,3.84f,teal);
        pole(x,3.97f,3.98f,.21f,.15f,gold);
        lifeRing(x);
    }
    glPushMatrix();
    glTranslatef(0,3.27f,3.92f);
    glRotatef(180,0,1,0);
    block(0,0,0,7.7f,1.38f,.29f,gold);
    block(0,0,.13f,7.51f,1.19f,.14f,navy);
    marinaName();
    glRotatef(180,0,1,0);
    block(0,0,.13f,7.51f,1.19f,.14f,navy);
    marinaName();
    glPopMatrix();
}

bool blockedByPier(float x,float y,float z) {
    if (y<1.7f && hitsBox(x+8.7f,z-13,.85f,.72f)) return true;
    if (fabsf(z-13.98f)<.47f && y<4.25f) {
        if (fabsf(fabsf(x)-3.6f)<.4f) return true;
        if (fabsf(x)<4 && y>2.36f) return true;
    }
    if (y<1.95f && (fabsf(z-7.64f)<.35f || fabsf(z-14.04f)<.35f))
        for (float edge : edges)
            if (fabsf(x-edge)<.35f) return true;
    return false;
}
