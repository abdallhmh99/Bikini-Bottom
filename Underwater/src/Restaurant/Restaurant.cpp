#include "Restaurant/Restaurant.h"

static void groundShadow() {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE);
    glColor4f(.22f,.13f,.06f,.26f);
    glBegin(GL_POLYGON);
    glVertex3f(-8.4f,.015f,5.4f); glVertex3f(8.4f,.015f,5.4f);
    glVertex3f(10.7f,.015f,1); glVertex3f(10.7f,.015f,-6.4f);
    glVertex3f(-6,.015f,-6.4f); glVertex3f(-8.4f,.015f,-5.4f);
    glEnd();
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

static void roof() {
    // كل لوح يصل بين نقطتين متتاليتين على القوس.
    for (int i=-6;i<6;i++) {
        float a=i*pi/12, b=(i+1)*pi/12;
        float z1=5.1f*sinf(a), z2=5.1f*sinf(b);
        float y1=3.57f+4.32f*cosf(a), y2=3.57f+4.32f*cosf(b);
        float length=hypotf(y2-y1,z2-z1);
        glPushMatrix();
        glTranslatef(0,(y1+y2)/2,(z1+z2)/2);
        glRotatef(atan2f(y1-y2,z2-z1)*180/pi,1,0,0);
        block(0,0,0,16,.17f,length+.08f,dark);
        block(0,0,0,16,.29f,length-.04f,i%2?honey:Color{191,132,75});
        for (float x : {-7.94f,7.94f})
            block(x,0,0,.82f,.8f,length+.12f,oak);
        glPopMatrix();
        for (float x : {-7.87f,7.87f}) {
            glColor3ub(139,88,53);
            glBegin(GL_TRIANGLES);
            glNormal3f(x>0?1:-1,0,0);
            glVertex3f(x,3.49f,0); glVertex3f(x,y1,z1); glVertex3f(x,y2,z2);
            glEnd();
        }
    }
    block(-2.3f,7.99f,0,1.45f,.25f,1.46f,steel);
    block(-2.3f,8.85f,0,.82f,1.76f,.82f,steel);
    beam(-1.99f,9.9f,0,1.19f,.82f,49,steel);
    block(-1.2f,10.3f,0,1.16f,.82f,.82f,steel);
    block(-.61f,10.3f,0,.04f,.59f,.59f,navy);
}

static void lattice(float x) {
    glPushMatrix();
    glTranslatef(x,0,0);
    glRotatef(90,0,1,0);
    // نقصّ كل عارضة مائلة عند قاعدة الجدار وعند القوس.
    for (int i=-4;i<=4;i++) {
        for (float s : {-1.f,1.f}) {
            float first=6,last=-6, offset=3.46f+i*2.42f;
            for (int j=-98;j<=98;j++) {
                float u=j*.05f, y=offset+s*u;
                float top=3.57f+4.26f*sqrtf(1-u*u/26.01f);
                if (y>=.83f && y<=top) {
                    first=std::min(first,u);
                    last=u;
                }
            }
            float center=(first+last)/2;
            if (last>first)
                beam(center,offset+s*center,0,(last-first)*1.414f,.155f,s*45,honey);
        }
    }
    glPopMatrix();
}

static void diningWalls() {
    block(0,-.16f,1.875f,16,.32f,6.25f,{195,139,91});
    block(-7.96f,1.81f,1.88f,.2f,3.62f,6.25f,teal);
    glPushMatrix();
    glTranslatef(-7.84f,0,0);
    glRotatef(90,0,1,0);
    porthole(-.31f,1.91f,0,.72f);
    porthole(-3.47f,1.91f,0,.72f);
    glPopMatrix();
    block(0,-.07f,partition,16,.14f,.58f,oak);
    block(0,3.83f,partition,16,1.94f,.18f,teal);
    block(-6.35f,1.46f,partition,3.3f,2.92f,.18f,teal);
    block(-2.3f,1.46f,partition,1.6f,2.92f,.18f,teal);
    block(2.6f,1.46f,partition,2.2f,2.92f,.18f,teal);
    block(6.65f,1.46f,partition,2.7f,2.92f,.18f,teal);
    block(0,.55f,partition,3,1.1f,.18f,teal);
    block(0,2.59f,partition,3,.58f,.18f,teal);
    for (float y : {1.12f,2.31f}) block(0,y,partition,3.24f,.15f,.46f,steel);
    for (float x : {-1.55f,1.55f}) block(x,1.7f,partition,.15f,1.23f,.4f,steel);
}

static void building() {
    diningWalls();
    roof();
    block(0,6.23f,partition,16,2.92f,.18f,teal);
    block(0,3.64f,5,16.3f,.64f,.59f,honey);
    block(0,3.17f,5,3.08f,.84f,.31f,oak);
    block(0,3.1f,-5,16,1.04f,.24f,oak);
    for (float s : {-1.f,1.f}) {
        block(s*4.83f,.51f,5.16f,6.97f,1.02f,.86f,oak);
        block(s*4.83f,1.025f,5.16f,6.97f,.09f,.88f,honey);
        block(s*8.02f,.51f,0,.9f,1.02f,10.69f,oak);
        block(s*7.96f,1.81f,-3.12f,.21f,3.62f,3.76f,oak);
        block(s*7.94f,1.8f,5,.82f,3.6f,.82f,oak);
        block(s*7.94f,1.8f,-5,.82f,3.6f,.82f,oak);
        block(s*1.43f,1.8f,5,.45f,3.6f,.49f,oak);
        block(s*7.98f,3.52f,0,.48f,.21f,10,oak);
        lattice(s*8.15f);
    }
    block(2,1.78f,-3.13f,.18f,3.56f,3.75f,oak);
    block(0,3.61f,-3.13f,16,.17f,3.75f,honey);
}

static void panels(const Door& door,bool front) {
    float w=door.width/2;
    for (float s : {-1.f,1.f}) {
        float x=door.x+s*w*(.5f+door.slide);
        float z=door.z+(front?.16f:-.13f);
        if (front) {
            for (float side : {-1.f,1.f})
                block(x+side*(w/2-.05f),1.38f,z,.1f,2.76f,.1f,teal);
            for (float y : {.1f,2.66f}) block(x,y,z,w,.2f,.12f,teal);
        } else {
            block(door.x+s*w,1.45f,door.z,.13f,2.9f,.24f,navy);
            block(x,1.44f,z,w,2.88f,.065f,navy);
            for (int i=-1;i<=1;i++)
                block(x+i*.255f,1.44f,z,.242f,2.8f,.079f,steel);
            glPushMatrix();
            glTranslatef(x,2.05f,z);
            glScalef(1,1,.29f);
            ball(0,0,0,.29f,navy);
            glScalef(1,1,1.64f);
            ball(0,0,0,.222f,aqua);
            glPopMatrix();
        }
        for (float side : {-1.f,1.f})
            block(x-s*(w/2-.15f),1.28f,z+side*.074f,.068f,.47f,.076f,gold);
    }
}

static void glass(float x,float y,float z,float w,float h) {
    glBegin(GL_QUADS);
    glColor4f(.26f,.89f,1,.26f);
    glVertex3f(x-w/2,y,z); glVertex3f(x+w/2,y,z);
    glVertex3f(x+w/2,y+h,z); glVertex3f(x-w/2,y+h,z);
    glEnd();
}

static void windows(float slide) {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE);
    for (float s : {-1.f,1.f}) {
        glass(s*4.6f,1.03f,5,6.8f,2.34f);
        glass(s*(.6f+1.2f*slide),.19f,5.16f,1.05f,2.38f);
    }
    glPushMatrix();
    glTranslatef(7.96f,0,1.87f);
    glRotatef(90,0,1,0);
    glass(0,.99f,0,6.24f,2.57f);
    glPopMatrix();
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

static void mirrorFace() {
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(5.39f,2.06f,-4.716f);
    for (int i=0;i<=32;i++) {
        float a=i*pi/16;
        glVertex3f(5.39f+.59f*cosf(a),2.06f+.59f*sinf(a),-4.716f);
    }
    glEnd();
}

// نستعمل الرسم نفسه في المشهد العادي وفي انعكاس المرآة.
static void drawRoom(const Restaurant& room) {
    groundShadow();
    GLfloat normal[]={.49f,.49f,.51f,1}, dim[]={.23f,.27f,.35f,1};
    if (!room.light) glLightModelfv(GL_LIGHT_MODEL_AMBIENT,dim);
    building();
    panels(room.front,true);
    panels(room.kitchen,false);
    panels(room.office,false);
    drawDining(room.light);
    drawKitchen(room.light);
    drawOffice();
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,normal);
    drawOutside(room.light);
    // نرسم الزجاج أخيراً حتى تظهر الأشياء خلفه.
    windows(room.front.slide);
}

static void drawMirror(const Restaurant& room) {
    // نحصر النسخة المعكوسة من الغرفة ضمن حدود المرآة.
    glEnable(GL_STENCIL_TEST);
    glStencilFunc(GL_ALWAYS,1,255);
    glStencilOp(GL_KEEP,GL_KEEP,GL_REPLACE);
    glColorMask(false,false,false,false);
    // نضع عمق الخلفية داخل المرآة فقط ونحافظ على عمق باقي المدينة.
    glDepthRange(1,1);
    glDepthFunc(GL_ALWAYS);
    mirrorFace();
    glDepthRange(0,1);
    glDepthFunc(GL_LESS);
    glColorMask(true,true,true,true);
    glStencilFunc(GL_EQUAL,1,255);
    glStencilOp(GL_KEEP,GL_KEEP,GL_KEEP);
    glPushMatrix();
    glTranslatef(0,0,-9.432f);
    glScalef(1,1,-1);
    drawRoom(room);
    glPopMatrix();
    glDisable(GL_STENCIL_TEST);

    // طبقة زرقاء خفيفة تحجز عمق المرآة قبل رسم الجدار.
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glColor4f(.5f,.85f,1,.17f);
    mirrorFace();
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);
}

void Restaurant::draw(bool showMirror) const {
    if (showMirror) drawMirror(*this);
    block(5,1.8f,-5,6,3.6f,.18f,oak);
    porthole(5.39f,2.06f,-4.89f,.79f);
    drawRoom(*this);
}

void drawRestaurant(const Camera& camera) {
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glPushMatrix();
    glTranslatef(0,.045f,restaurantZ);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_LIGHT0);
    GLfloat sun[]={.55f,.53f,.47f,1}, direction[]={-3,7,5,0};
    GLfloat ambient[]={.49f,.49f,.51f,1};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ambient);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,sun);
    glLightfv(GL_LIGHT0,GL_POSITION,direction);
    GLfloat warm[]={.84f,.64f,.36f,1};
    GLfloat lights[][4]={{-3.7f,2.7f,2,1},{3.7f,2.7f,2,1},{-2,3,-3.9f,1}};
    for (int i=0;i<3;i++) {
        GLenum id=GL_LIGHT1+i;
        glLightfv(id,GL_POSITION,lights[i]);
        glLightfv(id,GL_DIFFUSE,warm);
        glLightf(id,GL_QUADRATIC_ATTENUATION,.32f);
        if (restaurant.light) glEnable(id); else glDisable(id);
    }
    // يكفي رسم الانعكاس داخل المطعم فقط.
    float z=camera.z-restaurantZ;
    GLint bits=0;
    glGetIntegerv(GL_STENCIL_BITS,&bits);
    restaurant.draw(bits>0 && fabsf(camera.x)<8 && camera.y<3 && z>-4.71f && z<5.5f);
    glPopMatrix();
    glPopAttrib();
}
