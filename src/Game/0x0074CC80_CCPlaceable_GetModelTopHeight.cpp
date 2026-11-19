// Candidate for 0x0074CC80 CCPlaceable::GetModelTopHeight.

namespace Math {
__declspec(align(16)) class Vector4f {
public:
    Vector4f();
    float x, y, z, w;
};
}

class BoundsNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void ComputeBounds(Math::Vector4f* a0, Math::Vector4f* a1, Math::Vector4f* a2,
                               Math::Vector4f* a3, Math::Vector4f* a4, Math::Vector4f* a5,
                               Math::Vector4f* a6, Math::Vector4f* a7);
};

class SkelNode {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual BoundsNode* GetBoundsNode();
};

class AnimHolder {
public:
    char pad0[4];
    SkelNode* node;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimHolder* holder;
};

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual AnimBase* GetAnimation();
};

class CRules {
public:
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out);
};
extern CRules* g_rules;

// keeps its own CCPlaceable: C2621 member 'CCPlaceable::effects' of union 'CCPlaceable::<unnamed-tag>' has copy constructor
class CCPlaceable {
public:
    char pad0[0x70];
    SEffectsHolder effects;
    char pad1[0x128 - 0x74];
    float unk128;
    char pad2[0x4F0 - 0x12C];
    unsigned short appearance;
    float GetModelTopHeight();
};

// FUNCTION: 0x0074CC80
float CCPlaceable::GetModelTopHeight()
{
    AnimBase* anim = effects.GetAnimation();
    if (anim == 0)
        return 0.0f;
    unsigned short app = appearance;
    float f = 0.0f;
    bool ok = g_rules->GetFloat(0x5d, app, 0xdd1f4c1, &f);
    if (!ok || f == 0.0f) {
        SkelNode* node = anim->holder->node;
        if (node != 0 && node->GetBoundsNode() != 0) {
            Math::Vector4f arr[8];
            BoundsNode* b = anim->holder->node->GetBoundsNode();
            b->ComputeBounds(&arr[0], &arr[1], &arr[2], &arr[3], &arr[4], &arr[5], &arr[6], &arr[7]);
            float m = arr[0].z;
            if (arr[1].z > m) m = arr[1].z;
            if (arr[2].z > m) m = arr[2].z;
            if (arr[3].z > m) m = arr[3].z;
            if (arr[4].z > m) m = arr[4].z;
            if (arr[5].z > m) m = arr[5].z;
            if (arr[6].z > m) m = arr[6].z;
            if (arr[7].z > m) m = arr[7].z;
            return m - unk128;
        }
        return 0.0f;
    }
    return f;
}
