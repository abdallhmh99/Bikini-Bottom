#include "Common/Signs.h"
#include "Common/Shapes.h"
#include <cstring>

static GLuint menu, letters;
static GLYPHMETRICSFLOAT sizes[128];

bool loadSigns(HDC dc) {
    // صورة القائمة مضمّنة في البرنامج. يحفظ BMP الألوان بترتيب BGR.
    HBITMAP image = (HBITMAP)LoadImageW(GetModuleHandleW(nullptr),MAKEINTRESOURCEW(101),
                                       IMAGE_BITMAP,0,0,LR_CREATEDIBSECTION);
    if (!image) return false;
    BITMAP bmp{};
    GetObject(image,sizeof(bmp),&bmp);
    glGenTextures(1,&menu);
    glBindTexture(GL_TEXTURE_2D,menu);
    int error = gluBuild2DMipmaps(GL_TEXTURE_2D,3,bmp.bmWidth,bmp.bmHeight,
                                  GL_BGR_EXT,GL_UNSIGNED_BYTE,bmp.bmBits);
    DeleteObject(image);
    if (error) return false;

    HFONT font = CreateFontA(-64,0,0,0,FW_BLACK,FALSE,FALSE,FALSE,ANSI_CHARSET,
                             0,0,0,0,"Comic Sans MS");
    HGDIOBJ old = SelectObject(dc,font);
    letters = glGenLists(128);
    bool ok = wglUseFontOutlinesA(dc,0,128,letters,0.01f,0.035f,WGL_FONT_POLYGONS,sizes);
    SelectObject(dc,old);
    DeleteObject(font);
    return ok;
}


static void label(const char* title,float y,float width,float height,Color ink={119,42,24}) {
    float size = 0;
    for (int i=0;title[i];i++) size += sizes[(int)title[i]].gmfCellIncX;
    glPushMatrix();
    glTranslatef(-width/2,y,.245f);
    glScalef(width/size,height,1);
    glColor3ub(ink.r,ink.g,ink.b);
    glListBase(letters);
    glCallLists((GLsizei)strlen(title),GL_UNSIGNED_BYTE,title);
    glPopMatrix();
}

void marinaName() {
    label("REEF MARINA",-.29f,5.6f,.8f,cream);
}

void drawName() {

    label("KRUSTY",.09f,3.44f,1.f);
    label("KRAB",-.89f,2.4f,1.08f);
}

void drawMenu() {
    glPushMatrix();
    glTranslatef(-2.27f,2.02f,-1.08f);
    block(0,0,0,1.52f,1.82f,.13f,dark);
    block(0,0,.07f,1.43f,1.74f,.05f,honey);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D,menu);
    glColor3ub(255,255,255);
    glBegin(GL_QUADS);
    glNormal3f(0,0,1);
    glTexCoord2f(0,0); glVertex3f(-.66f,-.81f,.10f);
    glTexCoord2f(1,0); glVertex3f( .66f,-.81f,.10f);
    glTexCoord2f(1,1); glVertex3f( .66f, .81f,.10f);
    glTexCoord2f(0,1); glVertex3f(-.66f, .81f,.10f);
    glEnd();
    glDisable(GL_TEXTURE_2D);
    glPopMatrix();
}
