// Candidate for 0x0074BBC0 Geometry::SegmentIntersection2D.
struct Vec2f {
    float x, y;
};

class Geometry {
public:
    static bool SegmentIntersection2D(const Vec2f* p0, const Vec2f* p1, const Vec2f* q0, const Vec2f* q1, Vec2f* out);
};

// FUNCTION: 0x0074BBC0
bool Geometry::SegmentIntersection2D(const Vec2f* p0, const Vec2f* p1, const Vec2f* q0, const Vec2f* q1, Vec2f* out)
{
    double qy = q1->y - q0->y;
    double px = p1->x - p0->x;
    double py = p1->y - p0->y;
    double qx = q1->x - q0->x;
    float den = px * qy - qx * py;
    if (den == 0.0f) {
        return false;
    }
    double dy = p0->y - q0->y;
    double dx = p0->x - q0->x;
    float numT = dy * qx - dx * qy;
    float t = numT / den;
    float numU = dy * px - dx * py;
    float u = numU / den;
    if (t < 0.0f || t > 1.0f || u < 0.0f || u > 1.0f) {
        return false;
    }
    out->x = p0->x + t * px;
    out->y = p0->y + t * (p1->y - p0->y);
    return true;
}
