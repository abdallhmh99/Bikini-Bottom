#include "Core/World.h"
#include "Common/Shapes.h"

static GLUquadric* shape() {
    static GLUquadric* q = gluNewQuadric();
    return q;
}

void block(float x,float y,float z,float w,float h,float d,Color c) {
    const float points[][3] = {
        {-1,-1,-1},{1,-1,-1},{1,1,-1},{-1,1,-1},
        {-1,-1,1},{1,-1,1},{1,1,1},{-1,1,1}
    };
    const int faces[][4] = {{4,5,6,7},{1,0,3,2},{0,4,7,3},{5,1,2,6},{3,7,6,2},{0,1,5,4}};
    const float normals[][3] = {{0,0,1},{0,0,-1},{-1,0,0},{1,0,0},{0,1,0},{0,-1,0}};
    glColor3ub(c.r,c.g,c.b);
    glBegin(GL_QUADS);
    for (int i=0; i<6; i++) {
        glNormal3fv(normals[i]);
        for (int j : faces[i]) {
            const float* p = points[j];
            glVertex3f(x+p[0]*w/2, y+p[1]*h/2, z+p[2]*d/2);
        }
    }
    glEnd();
}

void ball(float x,float y,float z,float r,Color c) {
    glPushMatrix();
    glTranslatef(x,y,z);
    glColor3ub(c.r,c.g,c.b);
    gluSphere(shape(),r,12,8);
    glPopMatrix();
}

// الأسطوانة تبدأ من القاعدة وتتجه إلى الأعلى.
void pole(float x,float y,float z,float r,float height,Color c) {
    glPushMatrix();
    glTranslatef(x,y,z);
    glRotatef(-90,1,0,0);
    glColor3ub(c.r,c.g,c.b);
    gluCylinder(shape(),r,r,height,32,1);
    glTranslatef(0,0,height);
    gluDisk(shape(),0,r,32,1);
    glPopMatrix();
}
