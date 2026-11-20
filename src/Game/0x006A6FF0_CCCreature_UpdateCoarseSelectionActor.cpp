// Candidate for 0x006A6FF0 CCCreature::UpdateCoarseSelectionActor. Check: python tools/daocheck.py <this file>

namespace Math {
struct Vector4f {
    float x, y, z, w;
};

struct __declspec(align(16)) Matrix4x4f {
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    static void __cdecl TranslationFromVector4(Matrix4x4f* out, const Vector4f* v);
};
}

class CAppearance {
public:
    char pad0[0x60];
    float radius;  // 0x60
    __forceinline float GetRadius() const { return radius; }
};

class CoarseSelectionActor {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf0C(void* m);
};

class CCCreature {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual float GetHeight(bool useAppearance);  // slot 108
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void ReleaseAnimationState();  // slot 115
    virtual int IsDead();                  // slot 116

    char pad0[0x120 - 4];
    float position[4];            // 0x120
    char pad1[0x7B0 - 0x130];
    CAppearance* appearance;      // 0x7B0

    void* FindCoarseSelectionActor();
    void CreateCoarseSelectionActor();
    void UpdateCoarseSelectionActor();
};

static inline float Double(float r) { return r + r; }
static __forceinline bool Tall(float r, float h) { return h >= r + r; }

// FUNCTION: 0x006A6FF0
void CCCreature::UpdateCoarseSelectionActor()
{
    CoarseSelectionActor* actor = (CoarseSelectionActor*)FindCoarseSelectionActor();
    if (actor == 0)
    {
        CreateCoarseSelectionActor();
        return;
    }
    Math::Vector4f pos;
    pos.x = position[0];
    pos.y = position[1];
    pos.z = position[2];
    pos.w = 1.0f;
    if (IsDead())
    {
        pos.z = pos.z - GetHeight(false);
    }
    else
    {
        float r = appearance->radius;
        if (GetHeight(false) >= r * 2.0f)
            pos.z = (float)(pos.z - appearance->radius * 1.600000023841858);
        else
            pos.z = (float)(pos.z - appearance->radius * 1.7999999523162842);
    }
    Math::Matrix4x4f m;
    Math::Matrix4x4f::TranslationFromVector4(&m, &pos);
    actor->vf0C(&m);
}
