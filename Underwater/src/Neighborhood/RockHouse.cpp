#include "Common/Model.h"

// جميع أجزاء هذا المنزل مولّدة بالكود، بما فيها الأثاث الرملي والسهم.
static void triangle(std::vector<Triangle>& mesh, Point3 a, Point3 b, Point3 c, Point3 color) {
    // الضرب الاتجاهي يعطينا العمودي على الوجه. نوحّد طوله لحساب الإضاءة.
    Point3 n = cross(b-a, c-a);
    n = n * (1.0f / sqrtf(dot(n,n)));
    mesh.push_back({{{a,n,0,0}, {b,n,0,0}, {c,n,0,0}}, {color,0}});
}

static void box(std::vector<Triangle>& mesh, Point3 low, Point3 high, Point3 color) {
    // أربع زوايا للوجه الأول ثم الزوايا المقابلة له على محور Z.
    Point3 p[8] = {
        {low.x, low.y, low.z},  {high.x, low.y, low.z},
        {low.x, high.y, low.z}, {high.x, high.y, low.z},
        {low.x, low.y, high.z}, {high.x, low.y, high.z},
        {low.x, high.y, high.z},{high.x, high.y, high.z}
    };
    // نقسم كل وجه مستطيل إلى مثلثين.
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
    float r = rockRadius * cosf(angle);
    return {r*cosf(a), 3.8f*sinf(angle), r*sinf(a)};
}

static void furniture(std::vector<Triangle>& room) {
    Point3 sand{.88f,.62f,.33f}, wood{.58f,.31f,.16f}, cream{1,.91f,.68f};
    Point3 blue{.14f,.61f,.66f}, pink{.9f,.35f,.32f}, dark{.17f,.21f,.28f};

    // سجادة منخفضة تترك المدخل مفتوحًا.
    box(room, {-1.2f,0,-1.16f}, {1.2f,.012f,1.56f}, pink);
    box(room, {-1.1f,.012f,-1.06f}, {1.1f,.019f,1.46f}, cream);
    box(room, {-1.04f,.019f,-1}, {1.04f,.025f,1.4f}, pink);

    // أريكة رملية وطاولة صغيرة على اليسار.
    box(room, {-2.86f,0,-1.53f}, {-.85f,.44f,-.48f}, sand);
    box(room, {-2.86f,.44f,-1.53f}, {-.85f,1.1f,-1.29f}, sand);
    for (float x : {-2.86f,-1.07f})
        box(room, {x,.44f,-1.29f}, {x+.22f,.73f,-.48f}, sand);
    box(room, {-2.64f,.44f,-1.29f}, {-1.07f,.56f,-.49f}, cream);
    box(room, {-2.46f,.56f,-1.28f}, {-2.02f,.96f,-1.08f}, blue);
    box(room, {-1.97f,0,.38f}, {-1.69f,.45f,.66f}, wood);
    box(room, {-2.49f,.45f,.08f}, {-1.17f,.57f,.96f}, sand);

    // سرير ووسادة وغطاء عند الجهة اليمنى.
    box(room, {1.36f,0,-1.64f}, {2.9f,.39f,1.1f}, sand);
    box(room, {1.36f,.39f,-1.64f}, {2.9f,1.05f,-1.48f}, wood);
    box(room, {1.39f,.39f,-1.48f}, {2.87f,.57f,1.06f}, cream);
    box(room, {1.65f,.57f,-1.42f}, {2.61f,.73f,-.94f}, {1,1,.93f});
    box(room, {1.36f,.42f,-.71f}, {2.9f,.65f,1.1f}, blue);

    // تلفاز صغير على قاعدة في الخلف.
    box(room, {-.78f,0,-2.83f}, {.78f,.5f,-2.08f}, wood);
    box(room, {-.65f,.5f,-2.74f}, {.65f,1.38f,-2.15f}, dark);
    box(room, {-.55f,.61f,-2.15f}, {.34f,1.27f,-2.12f}, {.37f,.72f,.74f});
    for (float y : {.77f,1.05f})
        box(room, {.46f,y,-2.15f}, {.56f,y+.1f,-2.11f}, cream);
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
    box(lid, {-0.05f,3.75f,-0.05f}, {0.05f,4.8f,0.05f}, gold);
    box(lid, {-0.74f,4.46f,-0.05f}, {0.60f,4.55f,0.05f}, gold);
    triangle(lid, {0.52f,4.28f,0}, {0.95f,4.5f,0}, {0.52f,4.72f,0}, gold);
    furniture(rock.fixed);
}
