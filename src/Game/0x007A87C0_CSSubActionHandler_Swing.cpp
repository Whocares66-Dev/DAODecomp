// Candidate for 0x007A87C0 CSSubActionHandler::Swing.
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>
#include "CRules.h"  // verified class header (tools/adopt.py)
// Complete the shared helper's nonvirtual API from Command.h without changing layout.
#define GetFlag GetObject(unsigned int); int GetInteger(unsigned int); int GetFlag
#include "SubAction.h"  // verified class header (tools/adopt.py)
#undef GetFlag
// The shared vector view needs the nonvirtual insertion entry used here.
#define empty empty(); void push_back(const int&); bool unusedEmpty
#include <vector>
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
template<> std::vector<unsigned int>::vector(size_type);
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();
#undef empty
// These headers carry separate, incomplete views of shared support types.
#define BlockRef CommandBlockRef
#define CDataArrays CommandDataArrays
#define vector CommandVector
#define Template CommandTemplate
#define wstring CommandWString
#include "Command.h"
#undef wstring  // verified class header (tools/adopt.py)
#undef Template
#undef vector
#undef CDataArrays
#undef BlockRef
#pragma intrinsic(_ReadWriteBarrier)



#define V1(n) virtual void n();
#define V10(p) V1(p##0) V1(p##1) V1(p##2) V1(p##3) V1(p##4) V1(p##5) V1(p##6) V1(p##7) V1(p##8) V1(p##9)

class __declspec(align(16)) Vector3 {
public:
    float x, y, z, w;
    Vector3() {}
    static __forceinline float* UnitX();
    static float Magnitude(const Vector3& v);
    static void Normalized(Vector3* __restrict out, const Vector3* v);
    static float AngleBetween(const Vector3* a, const Vector3* b);
    static float __cdecl Elevation(const Vector3* v);
};
typedef Vector3 V4;
__forceinline Vector3 operator-(const Vector3& a, const Vector3& b) { Vector3 r; *(__m128*)&r = _mm_sub_ps(*(__m128*)&a, *(__m128*)&b); return r; }

__forceinline V4 NormalizeValue(const V4& v) { V4 r; Vector3::Normalized(&r, &v); return r; }

__forceinline float* Vector3::UnitX()
{
    static Vector3 s_vector;
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_vector.x = 1.0f;
        s_vector.y = 0.0f;
        s_vector.z = 0.0f;
    }
    return &s_vector.x;
}


void Vector3::Normalized(Vector3* __restrict out, const Vector3* v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f) {
        float* u = Vector3::UnitX();
        out->x = u[0];
        out->y = u[1];
        out->z = u[2];
        return;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
}

__forceinline V4 SubtractPoint(const V4& from, const V4& point) { __m128 rhs = _mm_load_ps(&point.x); __m128 lhs = _mm_load_ps(&from.x); _ReadWriteBarrier(); V4 r; *(__m128*)&r = _mm_sub_ps(lhs,rhs); return r; }


__forceinline V4 StrikeOffset(const V4& from, const V4& spot) {
    __m128 lhs = _mm_load_ps(&from.x); _ReadWriteBarrier(); V4 r; *(__m128*)&r = _mm_sub_ps(lhs, _mm_load_ps(&spot.x)); return r;
}




extern CRules* g_rules;


namespace SmartData {
class Attribute {
public:
    int Get();
};
}


class CCCreature;
class CCCombatData {
public:
    int pad0;
    unsigned int attackTargetId;
};

class CCObject {
public:
    V1(f0) V1(f1) V1(f2) V1(f3)
    virtual CCCreature* AsCreature();                         // slot 4
    V10(a) V10(b) V1(c0) V1(c1) V1(c2) V1(c3)                 // slots 5..28
    virtual float* GetStrikePoint(float* out, __m128* from);  // slot 29
    V1(d0) V1(d1) V1(d2) V1(d3) V1(d4) V1(d5) V1(d6) V1(d7)   // slots 30..37
    virtual unsigned char MeleeRingSpot(int id, __m128* out, float f, int a, int b);  // slot 38
    SmartData::Attribute attr;                                // +0x4
    char pad5[0x70 - 5];
    EffectsHolder effects;                                    // +0x70
    char pad74[0x120 - 0x78];
    float pos[4];                                             // +0x120
    float facing[4];                                          // +0x130
    int ForScript_IsDead();
};

class CCCreature : public CCObject {
public:
    V10(q) V10(r) V10(s) V10(t) V10(u) V10(w) V10(x) V1(l0) V1(l1) V1(l2) V1(l3) V1(l4) V1(l5) V1(l6)  // slots 39..115
    virtual int IsDead();                           // slot 116
    char pad140[0xc60 - 0x140];
    CCCombatData* combatData;                                  // +0xc60
    bool InStrikingReach(CCObject* target);
    void SignalAttackPending(void* param);
    bool GetSwingResults(int* result, int* wieldMask);
    int PlayAttackAnimationRow(int row);
    unsigned char IsRootMotionLunging();
    void StartRootMotionLunge(__m128* pos);
};



class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

namespace Combat {
unsigned char LineOfSight(void* a, void* b, unsigned int id, int d);
}

class CombatAnimTable {
public:
    unsigned int PickAnimation(void* firstValues, void* secondValues, void* thirdValues, unsigned int attackerId);
};



class CSSubActionHandler {
public:
    char pad0[0x60];
    CombatAnimTable combatAnimPicker;
    int Swing(void* subAction, void* command);
};

// FUNCTION: 0x007A87C0
int CSSubActionHandler::Swing(void* subAction, void* command)
{
    SubAction* sa = (SubAction*)subAction;
    CCCreature* c = ((CCObject*)command)->AsCreature();
    if (c != 0 && c->IsDead() != 1) {
        if (c->effects.GetEffectsFlags() & 4)
            return -8;
        unsigned int attackerId = c->attr.Get();

        if (sa->data->GetFlag(0) == 0) {
            unsigned int targetId = sa->data->GetObject(0);
            CCObject* t = g_clientExoApp->GetObjectById(targetId);
            if (t == 0 || t->ForScript_IsDead() != 0)
                return -7;
            if (!c->InStrikingReach(t))
                return -1;
            V4 n = NormalizeValue(*(V4*)t->pos - *(V4*)c->pos);
            if (fabs(Vector3::Elevation(&n)) > 60.0)
                return -1;
            if (!Combat::LineOfSight(c, t, targetId, 0))
                return -1;
            CCCreature* cc = c->AsCreature();
            int anim = 0;
            if (cc != 0) {
                int swing;
                int wield;
                int v = sa->data->GetInteger(2);
                if (v == 0) {
                    cc->SignalAttackPending((void*)targetId);
                    if (!cc->GetSwingResults(&swing, &wield))
                        return -1;
                } else {
                    swing = v;
                    wield = 3;
                }
                if (swing != 0) {
                    std::vector<unsigned int> v1(0);
                    std::vector<unsigned int> v2(0);
                    std::vector<unsigned int> v3(0);
                    v2.push_back(swing);
                    v1.push_back(wield);
                    unsigned int animationId = combatAnimPicker.PickAnimation(&v1, &v2, &v3, attackerId);
                    int row = 0;
                    C2DASource* table = g_rules->gdaStore->FindTable(0x68);
                    if (table != 0)
                        table->GetIntByRowId(animationId, 0x7a868a6a, &row);
                    anim = cc->PlayAttackAnimationRow(row);
                }
            }
            sa->durationMs = anim;
            if (anim > 0) {
                sa->data->SetFlag(0, 1);
                CCCreature* tc = t->AsCreature();
                if (tc != 0 && (tc->combatData == 0 || (unsigned int)c->attr.Get() != tc->combatData->attackTargetId || !tc->IsRootMotionLunging())) {
                    V4 spot;
                    spot.x = 0.0f;
                    spot.y = 0.0f;
                    spot.z = 0.0f;
                    int id = c->attr.Get();
                    if (t->MeleeRingSpot(id, (__m128*)&spot, 0.0f, 1, 0)) {
                    if (Vector3::Magnitude(SubtractPoint(*(V4*)c->pos, spot)) > 0.25f) {
                        V4 strike;
                        float* p = t->GetStrikePoint((float*)&strike, (__m128*)c->pos);
                        if (Vector3::AngleBetween((Vector3*)c->facing, &NormalizeValue(StrikeOffset(*(V4*)p, spot))) < 30.0)
                            cc->StartRootMotionLunge((__m128*)&spot);
                    }
                    } else return -5;
                }
            }
        } else {
        }
        return ((int (__thiscall *)(void*, SubAction*))SubAction::RemainingMs)(this, sa) <= 0;
    }
    return -1;
}
