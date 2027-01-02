#include "Core/Config.h"
#include "Common/Collision.h"
#include "Neighborhood/Neighborhood.h"
#include "AmusementPark/Park.h"
#include "Harbor/Harbor.h"
#include "Restaurant/Restaurant.h"

// dx و dz هما المسافة عن مركز العائق على كل محور.
bool hitsBox(float dx, float dz, float halfWidth, float halfDepth) {
    return fabsf(dx) < halfWidth && fabsf(dz) < halfDepth;
}

bool hitsCylinder(float dx, float dz, float radius) {
    return hypotf(dx,dz) < radius;
}

// نفحص نقطة الزائر. للمركبات فحوص خاصة تستبعد المركبة التي يقودها اللاعب.
bool blockedByWorld(float x, float y, float z) {
    return blockedByNeighborhood(x,y,z) || blockedByPark(x,y,z) ||
           blockedByHarbor(x,y,z) || blockedByRestaurant(x,y,z);
}

// عند تداخل منطقتين نعتمد أول شرط يتحقق.
float orbitClearance(float x, float z) {
    if (inRestaurant(x,z)) return 11.5f;
    if (inHarbor(x,z)) return 3;
    if (inPark(x,z)) return 11;
    if (inNeighborhood(x,z)) return 10;
    return 0;
}

// نختبر نقاطاً من العين نحو القدمين حتى لا نمر عبر عائق منخفض.
bool hitsMeshVertical(const std::vector<Triangle>& mesh, Point3 eye, float bottom) {
    for (float h = eye.y; h > bottom; h -= 0.32f) {
        if (touchesMesh(mesh,{eye.x,h,eye.z})) return true;
    }
    return false;
}

// نفحص كرة صغيرة حول موضع الكاميرا. يتيح ذلك المرور عبر فتحة الباب الفعلية.
static bool nearEdge(Point3 p, Point3 a, Point3 b) {
    Point3 edge = b-a;
    float length2 = dot(edge, edge);
    if (length2 < 0.0000001f) return false;
    // حصر النسبة بين صفر وواحد يضمن أن أقرب نقطة تقع على الحافة نفسها.
    float t = std::clamp(dot(p-a, edge) / length2, 0.0f, 1.0f);
    Point3 delta = (p-a) - edge*t;
    return dot(delta, delta) < COLLISION_RADIUS*COLLISION_RADIUS;
}

static bool touchesTriangle(const Triangle& triangle, Point3 p) {
    Point3 a = triangle.corners[0].position;
    Point3 b = triangle.corners[1].position;
    Point3 c = triangle.corners[2].position;
    // تجاهل المثلثات البعيدة قبل اختبار سطح المثلث وحوافه.
    if (p.x < std::min({a.x,b.x,c.x}) - COLLISION_RADIUS || p.x > std::max({a.x,b.x,c.x}) + COLLISION_RADIUS ||
        p.z < std::min({a.z,b.z,c.z}) - COLLISION_RADIUS || p.z > std::max({a.z,b.z,c.z}) + COLLISION_RADIUS ||
        p.y < std::min({a.y,b.y,c.y}) - COLLISION_RADIUS || p.y > std::max({a.y,b.y,c.y}) + COLLISION_RADIUS)
        return false;
    // نقارن مربعي المسافتين لتجنب حساب الجذر التربيعي.
    Point3 n = cross(b-a, c-a);
    float distance = dot(p-a, n);
    if (distance*distance >= COLLISION_RADIUS*COLLISION_RADIUS*dot(n,n)) return false;
    // نختبر داخل الوجه أولاً، ثم نفحص الحواف إذا كان الإسقاط خارج المثلث.
    if (dot(cross(b-a,p-a),n) >= 0 && dot(cross(c-b,p-b),n) >= 0 &&
        dot(cross(a-c,p-c),n) >= 0) return true;
    return nearEdge(p,a,b) || nearEdge(p,b,c) || nearEdge(p,c,a);
}

bool touchesMesh(const std::vector<Triangle>& mesh, Point3 p) {
    for (const Triangle& triangle : mesh) {
        if (touchesTriangle(triangle,p)) return true;
    }
    return false;
}
