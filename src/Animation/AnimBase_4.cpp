#include "AnimBase.h"
#include "VC8VectorAccess.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include <windows.h>

class SoundEventInstance {
public:
    bool IsPlaying(int arg);
    bool GetLengthMs(void* a, void* b);
};

class SlotAnim {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual bool s9();
    virtual float s10();
};

class SlotModel {
public:
    virtual void s0();
    virtual void s1();
    virtual SlotAnim* s2();
};

class SlotLod {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual SlotModel* s24();
};

class AnimModelLods {
public:
    char pad0[4];
    SlotLod* field4;
};

class GdaTables {
public:
    static void* __cdecl GetAnimName(int animId, bool* found);
};

void __cdecl _invalid_parameter_noinfo();

class AnimModel {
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
    virtual void vf60();
    virtual void vf64();
    virtual void vf68(int arg, ECBase::ECDynArray<unsigned int>* list);
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual unsigned int vfA4();
};

class MeshNode {
public:
    char pad0[0x24];
    unsigned int flags24;
    int value28;
};

// From src/Animation/0x00A5D4D0_AnimBase_GetVoiceLength.cpp
// FUNCTION: 0x00A5D4D0
float AnimBase::GetVoiceLength()
{
    SlotLod* lod = modelLods->field4;
    if (lod != 0) {
        SlotModel* m = lod->s24();
        if (m != 0) {
            SlotAnim* a = m->s2();
            if (a != 0 && a->s9()) {
                return a->s10();
            }
        }
    }
    if (voiceEvent != 0) {
        if (voiceEvent->IsPlaying(1)) {
            union {
                __int64 q;
                struct { unsigned lo; unsigned hi; } p;
            } len;
            len.p.lo = 0;
            len.p.hi = 0;
            if (voiceEvent->GetLengthMs(&len, 0)) {
                return (float)((double)(unsigned __int64)len.q / 1000.0);
            }
        }
    }
    return 0.0f;
}

// From src/Animation/0x00A5F300_AnimBase_SetRootBlendCurveById.cpp
// FUNCTION: 0x00A5F300
void AnimBase::SetRootBlendCurveById(int animId, void* curve, bool fadeIn)
{
    if (animId != 0) {
        bool found = false;
        void* name = GdaTables::GetAnimName(animId, &found);
        if (found) {
            void* tree = FindTreeNameForClip((const ECBase::ECString *)(name));
            if (tree != 0)
                SetBlendCurve(tree, curve, fadeIn, 0);
        }
    }
}

// From src/Animation/0x00A61500_AnimBase_SetMeshes28.cpp
// FUNCTION: 0x00A61500
bool AnimBase::SetMeshes28(void* model, int value)
{
    bool found = false;
    if (model != 0) {
        ECBase::ECDynArray<unsigned int> list(0);
        AnimModel* m = (AnimModel*)model;
        m->vf68(1, &list);
        unsigned int flags = m->vfA4();
        bool all = ((flags >> 16) & 1) != 0;
        unsigned int* base;
        if (VC8VectorFirst(list) != 0 && (VC8VectorFirst(list) == 0 ? 0 : (int)(VC8VectorLast(list) - VC8VectorFirst(list))) != 0) {
            base = VC8VectorFirst(list);
            if (VC8VectorFirst(list) > VC8VectorLast(list)) {
                _invalid_parameter_noinfo();
            }
            if (base >= VC8VectorLast(list)) {
                _invalid_parameter_noinfo();
            }
        } else {
            base = 0;
        }
        unsigned int count;
        if (VC8VectorFirst(list) == 0) {
            count = 0;
        } else {
            count = VC8VectorLast(list) - VC8VectorFirst(list);
        }
        for (unsigned int i = 0; i < count; ++i) {
            MeshNode* node = (MeshNode*)(base[i]);
            if (all || (node->flags24 & 0x4000)) {
                node->value28 = value;
                found = true;
            }
        }
    }
    return found;
}
