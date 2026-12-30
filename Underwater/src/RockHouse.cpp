#include "Model.h"

// جميع أجزاء هذا المنزل مولّدة بالكود، بما فيها الأثاث الرملي والسهم.
static void triangle(std::vector<Triangle>& mesh, Point3 a, Point3 b, Point3 c, Point3 color) {
    Point3 n = cross(b-a, c-a);
    n = n * (1.0f / sqrtf(dot(n,n)));
    mesh.push_back({{{a,n,0,0}, {b,n,0,0}, {c,n,0,0}}, {color,0}});
}

static void box(std::vector<Triangle>& mesh, Point3 low, Point3 high, Point3 color) {
    Point3 p[8];
    for (int i = 0; i < 8; ++i)
        p[i] = {i & 1 ? high.x : low.x, i & 2 ? high.y : low.y, i & 4 ? high.z : low.z};
    int faces[][4] = {{0,2,3,1},{4,5,7,6},{0,4,6,2},{1,3,7,5},{0,1,5,4},{2,6,7,3}};
    for (auto& f : faces) {
        triangle(mesh, p[f[0]], p[f[1]], p[f[2]], color);
        triangle(mesh, p[f[0]], p[f[2]], p[f[3]], color);
    }
}

// كل حلقة أصغر من التي تحتها حتى نصل إلى قمة القبة.
static Point3 ring(int level, int side) {
    float a = side * 2 * pi / 14;
    float angle = level * pi / 10;
    float r = 3.2f * cosf(angle);
    return {r*cosf(a), 3.0f*sinf(angle), r*sinf(a)};
}

void buildRockHouse(Model& rock) {
    auto& lid = rock.moving;
    for (int level = 0; level < 5; ++level) {
        for (int i = 0; i < 14; ++i) {
            Point3 a = ring(level, i), b = ring(level, i+1);
            Point3 c = ring(level+1, i), d = ring(level+1, i+1);
            float shade = 0.88f + 0.04f*((i*3 + level) % 5);
            Point3 brown = Point3{0.61f,0.38f,0.23f} * shade;
            triangle(lid, a, c, b, brown);
            if (level < 4) triangle(lid, b, c, d, brown);
        }
    }
    Point3 gold = {1,0.71f,0.12f};
    box(lid, {-0.05f,2.95f,-0.05f}, {0.05f,4.0f,0.05f}, gold);
    box(lid, {-0.74f,3.66f,-0.05f}, {0.60f,3.75f,0.05f}, gold);
    triangle(lid, {0.52f,3.48f,0}, {0.95f,3.7f,0}, {0.52f,3.92f,0}, gold);
    Point3 sand = {0.89f,0.64f,0.35f};
    box(rock.fixed, {-1.65f,0,-1.25f}, {-0.35f,0.45f,-0.35f}, sand);
    box(rock.fixed, {-1.65f,0.45f,-1.25f}, {-0.35f,1.04f,-1.04f}, sand);
    box(rock.fixed, {0.76f,0,-0.72f}, {1.02f,0.62f,-0.46f}, sand);
    box(rock.fixed, {0.34f,0.62f,-1.14f}, {1.44f,0.76f,-0.04f}, sand);
}
