#include "Restaurant/Restaurant.h"

static void grill() {
    block(-4.3f,.49f,-4.27f,2.5f,.98f,1.12f,steel);
    block(-4.3f,.99f,-4.27f,2.6f,.09f,1.19f,{62,62,65});
    for (int i=0;i<4;i++) ball(-5.2f+.6f*i,.8f,-3.69f,.086f,navy);
    for (float x : {-4.91f,-3.69f}) {
        block(x,.38f,-3.7f,1.19f,.55f,.05f,{169,180,184});
        block(x,.58f,-3.61f,1,.05f,.08f,steel);
    }
    for (float z : {-4.52f,-4.02f}) {
        pole(-5.08f,1.045f,z,.207f,.072f,dark);
        pole(-4.4f,1.045f,z,.207f,.072f,oak);
        block(-3.61f,1.088f,z,.4f,.079f,.35f,gold);
    }
    // شفاط الموقد.
    block(-4.3f,2.34f,-4.24f,2.76f,.18f,1.34f,steel);
    block(-4.3f,3.02f,-4.47f,.82f,1.09f,.75f,steel);
    for (int i=0;i<6;i++)
        block(-4.3f,2.46f+i*.065f,-4.24f-i*.04f,2.64f-i*.34f,.07f,1.3f-i*.095f,{161,174,175});
}

void drawKitchen(bool light) {
    block(-3,-.15f,-3.125f,10,.26f,3.75f,steel);
    for (int i=0;i<16;i++)
        for (int j=0;j<6;j++)
            block(-7.6875f+i*.625f,-.035f,-4.6875f+j*.625f,.624f,.07f,.624f,
                  (i+j)%2?Color{124,119,105}:Color{238,226,196});
    for (int i=0;i<8;i++) {
        float x=-7.375f+i*1.25f;
        block(x,1.79f,-5,1.25f,3.58f,.18f,steel);
        for (int j=0;j<3;j++) {
            block(x,.595f+j*1.19f,-4.92f,1.24f,1.18f,.044f,{163,197,181});
            for (float s : {-1.f,1.f}) ball(x+s*.52f,j*1.19f+.11f,-4.894f,.023f,steel);
        }
    }
    shadow(-6.7f,-4.18f,1.13f,.93f);
    shadow(-4.3f,-4.27f,1.75f,.8f);
    shadow(-.35f,-3.48f,1.98f,.76f);
    block(-6.7f,1.24f,-4.18f,1.62f,2.48f,1.26f,steel);
    for (float s : {-1.f,1.f}) {
        block(-6.7f+s*.4f,1.24f,-3.52f,.78f,2.43f,.13f,{184,196,193});
        block(-6.7f+s*.12f,1.35f,-3.41f,.058f,.71f,.09f,navy);
    }
    grill();
    block(-.35f,.97f,-3.48f,3.46f,.14f,1.13f,honey);
    for (float x : {-1.85f,1.15f})
        for (float z : {-3.89f,-3.07f}) block(x,.45f,z,.12f,.9f,.12f,oak);
    block(-.35f,1.91f,-4.57f,3.6f,.12f,.62f,oak);
    for (int i=0;i<3;i++)
        for (int j=0;j<=i+1;j++)
            pole(-1.51f+1.12f*i,1.97f+j*.051f,-4.55f,.245f,.045f,white);
    block(-2,3.24f,-4.73f,3.2f,.22f,.3f,teal);
    if (light) glDisable(GL_LIGHTING);
    block(-2,3.23f,-4.56f,3.05f,.13f,.05f,light?white:steel);
    glEnable(GL_LIGHTING);
}

void drawOffice() {
    const Color brass{224,166,65};
    block(5,-.15f,-3.125f,6,.3f,3.75f,{177,125,78});
    block(2.135f,1.79f,-3.13f,.1f,3.58f,3.72f,dark);
    block(5,3.41f,-4.78f,5.98f,.2f,.22f,dark);
    block(2.18f,3.41f,-3.13f,.24f,.2f,3.74f,oak);
    // سجادة ومدخل بين الخزنة والمكتب.
    block(4.4f,.012f,-2.24f,1.36f,.022f,1.44f,{159,49,35});
    block(4.4f,.026f,-2.24f,1.22f,.01f,1.3f,brass);
    block(4.4f,.034f,-2.24f,1.15f,.01f,1.23f,{174,54,41});

    block(3.32f,2.31f,-4.83f,1.35f,.78f,.085f,dark);
    block(3.32f,2.31f,-4.77f,1.21f,.64f,.05f,cream);
    block(3.32f,2.31f,-4.74f,1.07f,.49f,.03f,{104,141,72});
    ball(3.32f,2.31f,-4.73f,.176f,{43,92,54});

    // مكتب خشبي بحزامين ومقبضين وقفل.
    shadow(6.15f,-2.82f,1.31f,.8f);

    block(6.15f,.48f,-2.82f,2.04f,.96f,1.06f,oak);
    block(6.15f,.76f,-2.82f,2.07f,.05f,1.09f,dark);
    for (float s : {-1.f,1.f}) {
        block(6.15f+s*.66f,.495f,-2.82f,.114f,.99f,1.11f,brass);
        block(6.15f+s*1.05f,.58f,-2.82f,.09f,.09f,.44f,brass);
        for (float y : {.09f,.88f}) block(6.15f+s*.95f,y,-2.82f,.18f,.17f,1.12f,brass);
    }
    block(6.15f,.73f,-2.253f,.18f,.24f,.06f,brass);
    block(6.15f,.73f,-2.218f,.036f,.092f,.02f,dark);
    // المصباح الأخضر والكرسي.
    pole(5.61f,.99f,-2.85f,.21f,.055f,brass);
    pole(5.61f,1,-2.85f,.036f,.52f,brass);
    block(5.61f,1.55f,-2.85f,.52f,.21f,.33f,{48,160,67});
    block(5.61f,1.68f,-2.85f,.45f,.08f,.22f,leaf);
    block(6.18f,.48f,-4,.83f,.14f,.73f,honey);
    block(6.18f,1,-4.32f,.83f,1.1f,.12f,honey);
    for (float x : {5.83f,6.53f}) {
        for (float z : {-4.27f,-3.71f}) block(x,.42f,z,.086f,.84f,.086f,oak);
        block(x,.84f,-4,.12f,.09f,.74f,honey);
    }
    // الخزنة مكان صندوق الذهب، ووجهها باتجاه المكتب.
    glPushMatrix();
    glTranslatef(2.91f,0,-3.27f);
    glRotatef(55,0,1,0);
    shadow(0,0,.66f,.6f);
    block(0,.48f,0,.91f,.96f,.9f,navy);
    block(0,.48f,.47f,.78f,.81f,.1f,steel);
    ball(0,.51f,.55f,.153f,navy);
    ball(0,.51f,.63f,.097f,steel);
    glPopMatrix();
}
