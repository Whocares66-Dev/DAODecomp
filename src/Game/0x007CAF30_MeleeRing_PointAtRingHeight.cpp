struct __declspec(align(16)) Vec3 { float x, y, z; };

class MeleeRing {
public:
    float cx, cy, cz;
    Vec3 PointAtRingHeight(const Vec3& point);
};

// FUNCTION: 0x007CAF30
Vec3 MeleeRing::PointAtRingHeight(const Vec3& point)
{
    Vec3 r;
    r.x = point.x;
    r.y = point.y;
    r.z = cz;
    return r;
}
