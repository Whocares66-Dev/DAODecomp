// Candidate for 0x00545170 Animation::UpdateVector4Controller.

struct Vec4 {
    unsigned int x, y, z, w;
};

class Animation {
public:
    bool AnyTrackHasKey(void* base, unsigned int count, int stride, int start);
    float* GetNeutralVector4();
    float AccumulateOverrideVector4(void* outQuat, void* layers, unsigned int count, void* tracks, unsigned int base);
    void BlendTreeVector4(void* outQuat, void* layers, unsigned int count, void* tracks, unsigned int base);
    void ApplyAdditiveVector4(void* target, void* layers, unsigned int count, void* tracks, unsigned int base);
    void AccumulateWeightedVector4(void* accum, void* sample, float* totalWeight, float weight);

    void UpdateVector4Controller(void* p1, unsigned int p2, void* p3, unsigned int p4, void* p5, unsigned int p6,
                                 void* p7, unsigned int p8, int p9, int p10, unsigned int p11);
private:
    int pad0[4];
    Vec4* outVector;   // +0x10
};

// FUNCTION: 0x00545170
void Animation::UpdateVector4Controller(void* p1, unsigned int p2, void* p3, unsigned int p4, void* p5, unsigned int p6,
                                        void* p7, unsigned int p8, int p9, int p10, unsigned int p11)
{
    Vec4 b;
    Vec4 a;
    if (AnyTrackHasKey(p7, p8, p9, p11) == 1) {
        Vec4* n = (Vec4*)GetNeutralVector4();
        a.x = n->x;
        a.y = n->y;
        a.z = n->z;
        a.w = n->w;
        n = (Vec4*)GetNeutralVector4();
        b.x = n->x;
        b.y = n->y;
        b.z = n->z;
        b.w = n->w;
        float w = AccumulateOverrideVector4(&a, p3, p4, p7, p11);
        if (w < 1.0f) {
            BlendTreeVector4(&b, p1, p2, p7, p11);
            if (w > 0.0f) {
                float weight = w;
                float total = 1.0f - w;
                AccumulateWeightedVector4(&b, &a, &total, weight);
            }
        } else {
            b.x = a.x;
            b.y = a.y;
            b.z = a.z;
            b.w = a.w;
        }
        ApplyAdditiveVector4(&b, p5, p6, p7, p11);
        Vec4* o = outVector;
        o->x = b.x;
        o->y = b.y;
        o->z = b.z;
        o->w = b.w;
    }
}
