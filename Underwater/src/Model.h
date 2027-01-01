#pragma once
#include "World.h"
#include <vector>

struct Point3 {
    float x, y, z;
    Point3 operator-(Point3 p) const { return {x-p.x, y-p.y, z-p.z}; }
    Point3 operator*(float s) const { return {x*s, y*s, z*s}; }
};

inline float dot(Point3 a, Point3 b) {
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

inline Point3 cross(Point3 a, Point3 b) {
    return {a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x};
}

struct Surface {
    Point3 color = {1, 1, 1};
    GLuint texture = 0;
};

struct Corner {
    Point3 position, normal;
    float u, v;
};

struct Triangle {
    Corner corners[3];
    Surface surface;
};

// يمكن تحريك الباب أو القبة دون تحريك بقية المنزل.
struct Model {
    std::vector<Triangle> fixed, moving, glass;
};

void loadModel(Model& model, const char* name);
void drawMesh(const std::vector<Triangle>& mesh, float alpha = 1);
bool touchesMesh(const std::vector<Triangle>& mesh, Point3 eye);
void buildRockHouse(Model& rock);
constexpr float rockRadius = 4.1f;
