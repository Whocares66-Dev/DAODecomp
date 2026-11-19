struct Quaternion {
    float x, y, z, w;
    Quaternion() {}
    Quaternion(const Quaternion& o) { x = o.x; y = o.y; z = o.z; w = o.w; }
    Quaternion& operator=(const Quaternion& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
    ~Quaternion() {}
};

struct PartLookAtController {
    char pad0[0x44];
};

struct LookAt {
    char pad0[8];
    unsigned char followEyes;
    unsigned char followHead;
    unsigned char followBody;
    unsigned char shotFollowEyes;
    unsigned char shotFollowHead;
    unsigned char shotFollowBody;
    unsigned char shotLoaded;
    char pad1[0x10 - 0x0f];
    PartLookAtController eyesController;
    PartLookAtController headController;
    PartLookAtController bodyController;
    int state;
    char pad2[0x144 - 0xe0];
    unsigned char dirty;
    char pad3[0x15c - 0x145];
    Quaternion targetRotation;

    void RecomputeTargetRotation();
    static void __cdecl ApplyDegreeTuning();
    void ApplyPart(PartLookAtController* p, unsigned char flag, float dt, float* q, bool force);
    void Apply(float param_1, bool param_2);
};

// FUNCTION: 0x006CA990
void LookAt::Apply(float param_1, bool param_2)
{
    static unsigned char s_enabled;
    if (state != 0 && s_enabled != 0) {
        if (dirty != 0) {
            RecomputeTargetRotation();
        }
        ApplyDegreeTuning();
        unsigned char* puVar1 = &shotFollowEyes;
        if (shotLoaded == 0) {
            puVar1 = &followEyes;
        }
        Quaternion q = targetRotation;
        ApplyPart(&bodyController, puVar1[2], param_1, (float*)&q, param_2);
        ApplyPart(&headController, puVar1[1], param_1, (float*)&q, param_2);
        ApplyPart(&eyesController, *puVar1, param_1, (float*)&q, param_2);
        if (state == 2 && 0.0001 > q.x && 0.0001 > q.x && 0.0001 > q.x && q.w < 1.0001 && 0.9999 < q.w) {
            state = 0;
            return;
        }
    }
}
