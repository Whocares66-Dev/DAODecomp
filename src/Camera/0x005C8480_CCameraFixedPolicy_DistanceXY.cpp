namespace Math {
struct AABB {
    float min[3];
    float max[3];
    void DistanceSquared(const float* p);
};
}

double _CIsqrt();

class CCameraFixedPolicy {
public:
    char pad0[0x120];
    Math::AABB bounds;

    static float __stdcall DistanceXY(const float* pos, CCameraFixedPolicy* self);
};

__declspec(align(16)) struct AlignedPoint {
    float v[4];
};

// FUNCTION: 0x005C8480
float __stdcall CCameraFixedPolicy::DistanceXY(const float* pos, CCameraFixedPolicy* self) {
    AlignedPoint p;
    p.v[0] = pos[0];
    p.v[1] = pos[1];
    p.v[2] = 0.0f;
    self->bounds.DistanceSquared(p.v);
    double d = _CIsqrt();
    float r = (float)d;
    return r;
}
