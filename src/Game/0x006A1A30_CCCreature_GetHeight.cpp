// Candidate for 0x006A1A30 CCCreature::GetHeight.

#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

extern float g_defaultCreatureHeight;

class CAppearance {
public:
    int pad0[0x64 / 4];
    float height;  // 0x64
};

__declspec(align(16)) struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

class SceneNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(Vec4f* v);
    virtual void vf0C();
    virtual SceneNode* vf10(const std::wstring& name);
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual float* vf34(Vec4f* out);
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual SceneNode* vf4C();
};

class AnimRef {
public:
    int pad0;
    SceneNode* node;  // 0x4
};

class AnimBase {
public:
    char pad0[0x18];
    AnimRef* ref;  // 0x18
};

class SEffectsHolder {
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
    virtual AnimBase* GetAnimation();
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
    virtual float GetHeight(bool useAppearance);

    char pad0[0x70 - 4];
    SEffectsHolder effects;  // 0x70
    char pad1[0x7B0 - 0x74];
    CAppearance* appearance;  // 0x7B0
};

// FUNCTION: 0x006A1A30
float CCCreature::GetHeight(bool useAppearance)
{
    CAppearance* app = appearance;
    if (app != 0 && !useAppearance)
    {
        return app->height;
    }
    AnimBase* anim = effects.GetAnimation();
    if (anim != 0)
    {
        SceneNode* n = anim->ref->node;
        if (n != 0 && n->vf4C() != 0)
        {
            SceneNode* e;
            {
                std::wstring name(L"head");
                e = n->vf4C()->vf10(name);
            }
            if (e != 0)
            {
                Vec4f vec;
                vec.x = 0.0f;
                vec.y = 0.0f;
                vec.z = 0.0f;
                vec.w = 1.0f;
                e->vf18();
                e->vf08(&vec);
                double z = vec.z;
                Vec4f out;
                float* p = n->vf34(&out);
                return (float)(z - p[2]);
            }
        }
    }
    return g_defaultCreatureHeight;
}
