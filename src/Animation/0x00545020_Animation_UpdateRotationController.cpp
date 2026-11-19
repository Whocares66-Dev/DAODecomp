struct Quat {
    float x, y, z, w;
};

class Animation {
public:
    bool AnyTrackHasKey(void* base, unsigned int count, int stride, int start);
    float* GetNeutralRotation();
    float BlendRotations(Quat* out, void* entries, unsigned int count, void* tracks, unsigned int base);
    void BlendTreeRotation(Quat* out, void* entries, unsigned int count, void* tracks, unsigned int base);
    void ApplyAdditiveRotation(Quat* out, void* entries, unsigned int count, void* tracks, unsigned int base);
    void AccumulateWeightedRotation(Quat* accum, Quat* sample, float* totalWeight, float weight);

    void UpdateRotationController(void* p1, unsigned int p2, void* p3, unsigned int p4, void* p5, unsigned int p6,
                                  void* p7, unsigned int p8, int p9, int p10, unsigned int p11);
private:
    int pad0[4];
    Quat* outRotation;   // +0x10
};

// FUNCTION: 0x00545020
void Animation::UpdateRotationController(void* p1, unsigned int p2, void* p3, unsigned int p4, void* p5, unsigned int p6,
                                         void* p7, unsigned int p8, int p9, int p10, unsigned int p11)
{
    Quat a;
    Quat b;
    if (AnyTrackHasKey(p7, p8, p9, p11) == 1) {
        float* n = GetNeutralRotation();
        a.x = n[0];
        a.y = n[1];
        a.z = n[2];
        a.w = n[3];
        n = GetNeutralRotation();
        b.x = n[0];
        b.y = n[1];
        b.z = n[2];
        b.w = n[3];
        float w = BlendRotations(&a, p3, p4, p7, p11);
        if (w < 1.0f) {
            BlendTreeRotation(&b, p1, p2, p7, p11);
            if (w > 0.0f) {
                float weight = w;
                float total = 1.0f - w;
                AccumulateWeightedRotation(&b, &a, &total, weight);
            }
        } else {
            b.x = a.x;
            b.y = a.y;
            b.z = a.z;
            b.w = a.w;
        }
        ApplyAdditiveRotation(&b, p5, p6, p7, p11);
        Quat* o = outRotation;
        o->x = b.x;
        o->y = b.y;
        o->z = b.z;
        o->w = b.w;
    }
}
