#include "Model.h"

// نفحص كرة صغيرة حول موضع الكاميرا. يتيح ذلك المرور عبر فتحة الباب الفعلية.
static constexpr float radius = 0.23f;

static bool nearEdge(Point3 p, Point3 a, Point3 b) {
    Point3 edge = b-a;
    float length2 = dot(edge, edge);
    if (length2 < 0.0000001f) return false;
    float t = std::clamp(dot(p-a, edge) / length2, 0.0f, 1.0f);
    Point3 delta = (p-a) - edge*t;
    return dot(delta, delta) < radius*radius;
}

bool touchesMesh(const std::vector<Triangle>& mesh, Point3 p) {
    for (const Triangle& triangle : mesh) {
        Point3 a = triangle.corners[0].position;
        Point3 b = triangle.corners[1].position;
        Point3 c = triangle.corners[2].position;
        // تجاهل المثلثات البعيدة قبل اختبار سطح المثلث وحوافه.
        if (p.x < std::min({a.x,b.x,c.x}) - radius || p.x > std::max({a.x,b.x,c.x}) + radius ||
            p.z < std::min({a.z,b.z,c.z}) - radius || p.z > std::max({a.z,b.z,c.z}) + radius ||
            p.y < std::min({a.y,b.y,c.y}) - radius || p.y > std::max({a.y,b.y,c.y}) + radius)
            continue;
        Point3 n = cross(b-a, c-a);
        float distance = dot(p-a, n);
        if (distance*distance >= radius*radius*dot(n,n)) continue;
        if (dot(cross(b-a,p-a),n) >= 0 && dot(cross(c-b,p-b),n) >= 0 &&
            dot(cross(a-c,p-c),n) >= 0) return true;
        if (nearEdge(p,a,b) || nearEdge(p,b,c) || nearEdge(p,c,a)) return true;
    }
    return false;
}
