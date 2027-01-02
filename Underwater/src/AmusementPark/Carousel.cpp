#include "AmusementPark/Park.h"
#include "Common/Model.h"

static Model base, rotor;

void loadCarousel() {
    loadModel(base, "CarouselBase");
    loadModel(rotor, "CarouselRotor");
}

void drawCarousel(float angle) {
    // للجزأين نفس المركز في Blender. ندير المظلة والمقاعد فقط.
    drawMesh(base.fixed);
    glPushMatrix();
    glRotatef(angle, 0, 1, 0);
    drawMesh(rotor.fixed);
    glPopMatrix();
}
