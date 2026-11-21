namespace Math {
class CollisionObject {
public:
    virtual ~CollisionObject();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C() = 0;
    virtual bool IntersectSegment(void* from, void* to, void* hit, void* params, void* p5);
    virtual void SetMatrixA(void* matrix);
    virtual void SetMatrixB(void* matrix);
};

struct Vec3f {
    float x, y, z;
    Vec3f() { x = 0.0f; y = 0.0f; z = 0.0f; }
};

class AABB : public CollisionObject {
public:
    int pad0[(0x110 - 4) / 4];
    Vec3f min;
    int pad11C;
    Vec3f max;
    int pad12C;
    Vec3f center;
    int pad13C;

    AABB(void* points, unsigned int count) throw();
    void UpdateCenter();
    virtual void vf0C();
};
}

// FUNCTION: 0x004D2B90
Math::AABB::AABB(void* points, unsigned int count) throw()
{
    min.x = 9.999999944957273e+32f;
    min.y = 9.999999944957273e+32f;
    min.z = 9.999999944957273e+32f;
    max.x = -9.999999944957273e+32f;
    max.y = -9.999999944957273e+32f;
    max.z = -9.999999944957273e+32f;
    if (count > 0) {
        float* p = (float*)points + 2;
        unsigned int n = count;
        do {
            min.x = (min.x < p[-2]) ? min.x : p[-2];
            min.y = (min.y < p[-1]) ? min.y : p[-1];
            min.z = (min.z < p[0]) ? min.z : p[0];
            max.x = (max.x > p[-2]) ? max.x : p[-2];
            max.y = (max.y > p[-1]) ? max.y : p[-1];
            max.z = (max.z > p[0]) ? max.z : p[0];
            p += 4;
            n = n - 1;
        } while (n != 0);
    }
    UpdateCenter();
}
void Math::AABB::UpdateCenter() {
 center.x = (max.x + min.x) * 0.5;
 center.y = (max.y + min.y) * 0.5;
 center.z = (max.z + min.z) * 0.5;
}


