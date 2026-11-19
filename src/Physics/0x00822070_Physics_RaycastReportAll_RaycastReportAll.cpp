class NxUserRaycastReport {
public:
    virtual void onHit() = 0;
    virtual void vf04();
};

struct V3 {
    float x, y, z;
    V3& operator=(const V3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};
struct Ray6 {
    V3 a, b;
};

namespace Physics {
class RaycastReportAll : public NxUserRaycastReport {
public:
    RaycastReportAll(int a, float b, int c, int d, const Ray6* e, bool f);
    virtual void onHit();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    float unk14;
    Ray6 r;
    bool unk30;
};
}

// FUNCTION: 0x00822070
Physics::RaycastReportAll::RaycastReportAll(int a, float b, int c, int d, const Ray6* e, bool f)
{
    unk14 = b;
    unk4 = a;
    unk8 = c;
    unkC = d;
    unk10 = 0;
    r.a = e->a;
    r.b = e->b;
    unk30 = f;
}
