// بيئة تجربة فقط. إحداثيات المدينة تُحدّد عند الدمج.
#include "Harbor.h"

static void sea(float depth) {
    glDisable(GL_LIGHTING);

    float light = 1 - 0.70f*depth;
    // نفس لون الضباب عند نهاية الخندق حتى لا تظهر حدود أرض الاختبار.
    GLfloat water[] = {0.1f*light,0.64f*light,0.81f*light,1};
    glClearColor(water[0],water[1],water[2],1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glFogfv(GL_FOG_COLOR,water);
    glFogi(GL_FOG_MODE,GL_LINEAR);
    glFogf(GL_FOG_START,15);
    glFogf(GL_FOG_END,40-12*depth);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_FOG);
}

static void lightRays(float depth) {
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT);
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_QUADS);
    glColor4f(0.19f,0.88f,0.91f,0);
    glVertex2f(-1,0); glVertex2f(1,0);
    glColor4f(0.19f,0.88f,0.91f,0.55f*(1-depth));
    glVertex2f(1,1); glVertex2f(-1,1);
    glEnd();
    for (int i=0; i<6; i++) {
        float x = 0.14f + i*0.17f;
        glBegin(GL_TRIANGLE_STRIP);
        for (int j=-1; j<=1; j++) {
            glColor4f(0.82f,1,1,j==0 ? 0.12f*(1-depth) : 0);
            glVertex2f(x+j*0.1f,1);
            glColor4f(0.82f,1,1,0);
            glVertex2f(x-0.55f+j*0.14f,-0.4f);
        }
        glEnd();
    }
    glPopAttrib();
}

static void testGround(float time) {
    // مقطع خندق مؤقت. حافته عند Z=4 وأرضه عند Y=-12.
    glDisable(GL_LIGHTING);
    for (int side : {-1,1}) {
        for (int x=-40; x<50; ++x) {
            glBegin(GL_TRIANGLE_STRIP);
            for (int z=6; z<=48; ++z) {
                for (int i=x; i<=x+1; ++i) {
                    float wave = sinf(1.2f*i+time)+cosf(1.5f*z-time);
                    float shine = 0.05f*std::max(0.0f,wave);
                    glColor3f(0.94f+shine,0.84f+shine,0.60f+shine);
                    glVertex3f(i,0,10+side*z);
                }
            }
            glEnd();

            glBegin(GL_TRIANGLE_STRIP);
            for (int layer=0; layer<4; ++layer) {
                for (int i=x; i<=x+1; ++i) {
                    float noise = 0.32f*sinf(i*1.7f+side);
                    if (layer==0) {
                        glColor3f(0.23f+noise*0.18f,0.62f,0.65f);
                        glVertex3f(i,0,10+side*6);
                    } else if (layer==1) {
                        glColor3f(0.13f,0.44f+noise*0.18f,0.54f);
                        glVertex3f(i,-2+noise,10+side*(5.4f+noise));
                    } else if (layer==2) {
                        glColor3f(0.07f,0.30f+noise*0.17f,0.48f);
                        glVertex3f(i,-7-noise,10+side*(5.2f-noise));
                    } else {
                        glColor3f(0.04f,0.21f+noise*0.14f,0.34f);
                        glVertex3f(i,-12,10+side*(4.6f+noise));
                    }
                }
            }
            glEnd();
        }
    }
    glBegin(GL_QUADS);
    glColor3ub(11,47,79);
    glVertex3f(-40,-12,4); glVertex3f(50,-12,4);
    glVertex3f(50,-12,16); glVertex3f(-40,-12,16);
    glEnd();
}

void showTestScene(int view, int width, int height, const Launch& launch, float time) {
    if (width<1 || height<1) return;
    glViewport(0,0,width,height);
    float y = -10.8f + launch.height();
    float depth = view==2 ? std::clamp(-y/11,0.0f,1.0f) : 0;
    sea(depth);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float aspect = float(width)/height;
    float fov = aspect>=1.7f ? 49 : 2*atanf(0.775f/aspect)*180/pi;
    gluPerspective(fov,aspect,0.1,80);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    if (view==1) gluLookAt(6.25,5.4,-11.05, 0.25,0.62,0, 0,1,0);
    if (view==2) gluLookAt(19.6,y+6.5f,13.5, 7,y+4.21f,10, 0,1,0);
    if (view==3) gluLookAt(-13,6,10, 7,4.2,10, 0,1,0);
    if (view==4) gluLookAt(7,2.15,-0.15, 7,1.04,2.3, 0,1,0);

    testGround(time);
    glEnable(GL_COLOR_MATERIAL);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    GLfloat sun[] = {0.33f,0.9f,-0.4f,0};
    GLfloat ambient[] = {0.54f-0.09f*depth,0.55f-0.04f*depth,0.60f,1};
    GLfloat light[] = {0.55f,0.51f,0.45f,1};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,ambient);
    glLightfv(GL_LIGHT0,GL_POSITION,sun);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,light);
    glPushMatrix();
    glTranslatef(-1.5f,0,0);
    drawParking();
    glPopMatrix();
    glPushMatrix();
    glTranslatef(7,0,2.3f);
    drawLaunchButton(launch.flying);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(7,-10.8f,10);
    // مصباح جانبي ثابت يضيء الصاروخ عند المنصة.
    GLfloat position[] = {0.8f,2.31f,2.08f,1};
    GLfloat direction[] = {-0.36f,0.08f,-1};
    GLfloat warm[] = {0.88f,0.75f,0.46f,1};
    glEnable(GL_LIGHT1);
    glLightfv(GL_LIGHT1,GL_POSITION,position);
    glLightfv(GL_LIGHT1,GL_SPOT_DIRECTION,direction);
    glLightfv(GL_LIGHT1,GL_DIFFUSE,warm);
    glLightf(GL_LIGHT1,GL_SPOT_CUTOFF,39);
    glLightf(GL_LIGHT1,GL_SPOT_EXPONENT,5);
    drawPlatform();
    glTranslatef(0,launch.height(),-launch.offset());
    glRotatef(70,0,1,0);
    drawRocket(launch.flying,time);
    glDisable(GL_LIGHT1);
    glPopMatrix();
    lightRays(depth);
}
