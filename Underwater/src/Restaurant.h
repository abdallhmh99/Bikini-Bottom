#pragma once
#include "World.h"
#include "Shapes.h"

constexpr Color oak{148,92,54}, honey{197,141,82}, dark{91,47,35};
constexpr Color teal{127,165,165}, white{255,249,222}, steel{121,136,147};
constexpr Color tomato{221,52,46}, leaf{94,180,83};
constexpr float partition = -1.25f;
struct TablePosition {float x,z;};
constexpr TablePosition tables[] = {{-6.06f,1.3f},{-2.35f,2.75f},{5.55f,2.65f}};

struct Door {
    float x,z,width;
    bool open = false;
    float slide = 0;
};
struct Restaurant {
    Door front{0,5,2.4f};
    Door kitchen{-3.9f,partition,1.6f};
    Door office{4.5f,partition,1.6f};
    bool light = true;
    void interact(float x,float z);
    void update(float dt,float x,float z);
    bool blocked(float x,float z) const;
    void draw(bool showMirror) const;
};

void beam(float x,float y,float z,float length,float width,float angle,Color color);
void shadow(float x,float z,float rx,float rz);
void drawOutside(bool light);
void drawDining(bool light);
void porthole(float x,float y,float z,float r);
void drawKitchen(bool light);
void drawOffice();
bool loadSigns(HDC dc);
void drawMenu();
void drawName();
void barrel(float x,float z,float scale);

constexpr float restaurantZ=-17;
constexpr float signX=5.8f, signZ=8.2f;
extern Restaurant restaurant;
bool inRestaurant(float x,float z);
bool blockedByRestaurant(float x,float y,float z);
void drawRestaurant(const Camera& camera);
void drawReefProp(const char* name,float x,float z,float size);
