// Candidate for 0x006CA450 LookAt::GetModelEyePlacement.
#include <xmmintrin.h>
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
// The shared Vector4f declaration is missing UnitW, defined in Core.
#define NormalizedXYZ(...) NormalizedXYZ(__VA_ARGS__); static void* __cdecl UnitW()
#include "Quaternion.h"
#undef NormalizedXYZ
struct ObjA {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Quaternion* out);
};

struct ObjC {
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Quaternion* out);
    virtual void vf3(Quaternion* out);
};

struct ObjB {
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
    virtual ObjC* vf31(int arg);
};

struct EyeModel {
    char pad0[4];
    ObjA a4;
    ObjB a8;
};

struct LookAtCfg {
    char pad0[8];
    unsigned char f8;
    unsigned char f9;
    unsigned char fA;
    unsigned char shotFollowEyes;   // +0xB
    unsigned char shotFollowHead;   // +0xC
    unsigned char pad1;
    unsigned char shotLoaded;       // +0xE
    char pad2[0x78 - 0x0f];
    Quaternion rot;                 // +0x78
    char pad3[0xb4 - 0x88];
    unsigned char flagB4;           // +0xB4
};

struct AimInfo {
    int first;
    Quaternion* vec;  // +4
};

struct LookAt {
    static Quaternion s_modelEyeRotation;
    static bool __cdecl GetModelEyePlacement(LookAtCfg* cfg, void* model, Quaternion* outPos, Quaternion* outRot, Quaternion* outUp, AimInfo* aimInfo);
};



// FUNCTION: 0x006CA450
bool __cdecl LookAt::GetModelEyePlacement(LookAtCfg* cfg, void* model, Quaternion* outPos, Quaternion* outRot, Quaternion* outUp, AimInfo* aimInfo)
{
    if (aimInfo != 0) {
        Quaternion* src = aimInfo->vec;
        if (src != 0) {
            *(__m128*)outPos = *(__m128*)src;
            return true;
        }
    }
    int ebx0 = (int)model;
    if (ebx0 != 0) ebx0 -= 8;
    if (ebx0 == 0) return false;
    {
        EyeModel* eb = (EyeModel*)ebx0;
        ObjC* p = 0;
        bool flag = false;
        if (aimInfo != 0) {
            p = eb->a8.vf31(aimInfo->first);
        }
        if (p == 0) {
            p = eb->a8.vf31(5);
            if (p != 0) {
                flag = true;
            } else {
                p = eb->a8.vf31(6);
                if (p == 0) {
                    p = eb->a8.vf31(1);
                }
            }
        }
        if (p == 0) return false;
        {
            Quaternion t0;
            eb->a4.vf4(&t0);
            if (outRot != 0) {
                outRot->x = t0.x;
                outRot->y = t0.y;
                outRot->z = t0.z;
                outRot->w = t0.w;
            }
            if (outPos != 0) {
                Quaternion v;
                v.x = 0.0; v.y = 0.0; v.z = 0.0; v.w = 1.0;
                p->vf2(&v);
                outPos->x = v.x;
                outPos->y = v.y;
                outPos->z = v.z;
            }
            if (outUp != 0) {
                if (flag && cfg != 0) {
                    char* base; if (cfg->shotLoaded) base = (char*)cfg + 0xb; else base = (char*)cfg + 0x8;
                    if (base[2] == 0 || cfg->flagB4 == 0) {
                        Quaternion v;
                        v.x = 0.0; v.y = 0.0; v.z = 0.0; v.w = 1.0;
                        p->vf3(&v);
                        v = Quaternion::Multiply(v, s_modelEyeRotation);
                        // This caller uses the VC8 hidden result buffer ABI for Conjugate.
                        typedef Quaternion (Quaternion::*ConjugateValue)();
                        ConjugateValue conjugate = reinterpret_cast<ConjugateValue>(&Quaternion::Conjugate);
                        v = Quaternion::Multiply(v, (cfg->rot.*conjugate)());
                        ((Math::VectorUA4f*)outUp)->Math::VectorUA4f::VectorUA4f(*(Math::VectorUA4f*)&Quaternion::Multiply((t0.*conjugate)(), v));
                        return true;
                    }
                }
                void* u = Math::Vector4f::UnitW();
                outUp->x = ((Quaternion*)u)->x;
                outUp->y = ((Quaternion*)u)->y;
                outUp->z = ((Quaternion*)u)->z;
                outUp->w = ((Quaternion*)u)->w;
                return true;
            }
            return true;
        }
    }
    return false;
}
