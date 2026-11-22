#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>
#include <CRules.h>
#include "VisualEffectParams.h"  // verified class header (tools/adopt.py)
namespace Math {
struct Vector4f {
    float x,y,z,w;
    static float Distance2D(const Vector4f*,const Vector4f*);
};
}
class Vector3 {
public:
    float x,y,z;
    static float* Zero();
    static __forceinline float* UnitX();
    static Math::Vector4f* Normalized(Math::Vector4f* __restrict out, const Math::Vector4f* __restrict v);
};
__forceinline float* Vector3::UnitX() {
    static Vector3 s_vector;
    static unsigned s_guard;
    if((s_guard&1)==0) {
        s_guard|=1;
        s_vector.x=1.0f; s_vector.y=0.0f; s_vector.z=0.0f;
    }
    return &s_vector.x;
}
// Keeping this callee visible proves its temporary input does not escape.
Math::Vector4f* Vector3::Normalized(Math::Vector4f* __restrict out, const Math::Vector4f* __restrict v) {
    float lenSq=v->x*v->x+v->y*v->y+v->z*v->z;
    if(lenSq<=0.000001f) { float* u=Vector3::UnitX(); out->x=u[0]; out->y=u[1]; out->z=u[2]; return out; }
    float len=(float)sqrt((double)lenSq);
    float r=1.0f/len;
    out->x=v->x*r; out->y=v->y*r; out->z=v->z*r;
    return out;
}
class CCObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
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
    virtual void vf68();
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
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual void vf19C();
    virtual void vf1A0();
    virtual void vf1A4();
    virtual void vf1A8();
    virtual void vf1AC();
    virtual void vf1B0();
    virtual void vf1B4();
    virtual void vf1B8();
    virtual void vf1BC();
    virtual void vf1C0(const Math::Vector4f*);
    int pad4[(0x120-4)/4];
    Math::Vector4f position;
    void SetPosition(const Math::Vector4f*,bool);
};
class CCCreature : public CCObject {
public:
    int pad130[(0x254-0x130)/4];
    int unk254;
};
class CCArea;
class CCVisualEffect : public CCObject {
public:
    int pad130[(0x44c-0x130)/4];
    int unk44C;
};
class AimRecord { public: Math::Vector4f position; };
class AbilityTargeting { public: int pad0[0x40/4]; int ability; int pad44[4]; int scriptRequest; };
class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned);
    CCCreature* GetControlledCreature();
    CCArea* GetControlledCreatureArea();
};
extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;
float __fastcall ClampReach60(CCCreature*,float);
class Stub { public: void FreeBuffer_0xC(); };
// Retain the local parameter lifetime and tint cleanup around the verified layout.
class ScopedVisualEffectParams : public VisualEffectParams {
public:
    ScopedVisualEffectParams() { f0=0; owner=-1; scale=1.0f; tint=0; }
    ~ScopedVisualEffectParams() { ((Stub*)this)->FreeBuffer_0xC(); }
};
class VfxManager {
public:
    static VfxManager* Get();
    CCVisualEffect* Find(unsigned);
    void Remove(unsigned,bool);
    int Place(VisualEffectParams*,int,int,const Math::Vector4f*,const Math::Vector4f*,int);
};
class GameModeExplore {
public:
    int pad0[0xcc/4];
    unsigned cursorObject;
    AimRecord* cursorHit;
    static AbilityTargeting g_abilityTargeting;
    static int g_abilityTargetShape,g_abilityTargetAoeIdx,g_aimRing;
    static bool g_aimRemake;
    static float g_aimSize,g_aimLength;
    static Math::Vector4f g_aimCentre,g_aimDirection;
    int GetAimTargetType();
    bool AimObjectValid(unsigned,unsigned);
    bool AimRecordValid(AimRecord*,unsigned char);
    int AimRingEffect(int,char);
    void MarkAimedArea();
    void UpdateAim();
};
// FUNCTION: 0x00710F80
void GameModeExplore::UpdateAim() {
    GameModeExplore* savedThis=this;
    unsigned id = cursorObject;
    AimRecord* record = cursorHit;
    bool valid = AimObjectValid(id, ((GameModeExplore*)&g_abilityTargeting)->GetAimTargetType()) ||
        AimRecordValid(record, ((GameModeExplore*)&g_abilityTargeting)->GetAimTargetType());
    if (g_abilityTargetShape && valid) {
        __declspec(align(16)) Math::Vector4f pos;
        pos.x=0.0f; pos.y=0.0f; pos.z=0.0f;
        bool outOfReach=false;
        CCObject* object = g_clientExoApp->GetObjectById(id);
        if (object) *(__m128*)&pos=*(__m128*)&object->position;
        else if (record) *(__m128*)&pos=*(__m128*)&record->position;
        CCCreature* creature=g_clientExoApp->GetControlledCreature();
        if (creature) {
            if (g_abilityTargeting.ability && g_abilityTargetShape==1) {
                int rangeRow;
                g_rules->GetInt(1,g_abilityTargeting.ability,0x81f2a384,&rangeRow);
                float range=0.0f;
                g_rules->GetFloat(0x86,rangeRow,0x45bd822c,&range);
                range=ClampReach60(creature,range);
                _ReadWriteBarrier();
                if (Math::Vector4f::Distance2D(&pos,&creature->position)>range) outOfReach=true;
                else outOfReach=false;
            } else if (g_abilityTargeting.scriptRequest) outOfReach=false;
            if (g_abilityTargetShape==1) {
                *(__m128*)&g_aimCentre=*(__m128*)&pos;
                Vector3::Zero();
            } else {
                if (g_abilityTargetShape==2 && object && outOfReach) {
                    VfxManager::Get()->Remove(g_aimRing,false);
                    g_aimRing=-1;
                    MarkAimedArea();
                    return;
                }
                *(__m128*)&g_aimCentre=*(__m128*)&creature->position;
                pos.z=g_aimCentre.z;
                __declspec(align(16)) Math::Vector4f difference;
                *(__m128*)&difference=_mm_sub_ps(*(__m128*)&g_aimCentre,*(__m128*)&pos);
                *(__m128*)&g_aimDirection=*(__m128*)Vector3::Normalized(&pos,&difference);
            }
        }
        int effect=AimRingEffect(g_abilityTargetShape,outOfReach);
        bool remake=true;
        CCVisualEffect* visual=VfxManager::Get()->Find(g_aimRing);
        if (g_aimRing!=-1 && !g_aimRemake && visual) remake=effect!=visual->unk44C;
        g_aimRemake=false;
        if (remake) {
            float scale;
            if (g_abilityTargetAoeIdx==0) {
                if (g_abilityTargetShape==1) {
                    if(g_abilityTargeting.ability) g_rules->GetFloat(1,g_abilityTargeting.ability,0x5e269fd0,&g_aimSize);
                    scale=(float)(g_aimSize/10.0);
                } else if (g_abilityTargetShape==2) {
                    if(g_abilityTargeting.ability) {
                        g_rules->GetFloat(1,g_abilityTargeting.ability,0x5e269fd0,&g_aimSize);
                        g_rules->GetFloat(1,g_abilityTargeting.ability,0x750bcc13,&g_aimLength);
                    }
                    scale=(float)(g_aimLength/10.0);
                } else {
                    scale=1.0f;
                    g_aimSize=10.0f; g_aimLength=10.0f;
                    goto placeRing;
                }
            } else {
                if(g_abilityTargeting.ability) {
                    C2DASource* table=g_rules->gdaStore->FindTable(0x60);
                    if(table) table->GetFloatByRowId(g_abilityTargetAoeIdx,0xae283c02,&g_aimSize);
                }
                scale=(float)(g_aimSize/10.0);
            }
            if(scale==0.0f) { g_aimSize=10.0f; g_aimLength=10.0f; scale=1.0f; }
placeRing:
            if(g_aimRing!=-1) VfxManager::Get()->Remove(g_aimRing,false);
            CCArea* area=g_clientExoApp->GetControlledCreatureArea();
            CCCreature* controlled=g_clientExoApp->GetControlledCreature();
            if(area && controlled) {
                ScopedVisualEffectParams params;
                params.f0=effect;
                params.owner=controlled->unk254;
                params.scale=scale;
                g_aimRing=VfxManager::Get()->Place(&params,g_aimRing,2,&g_aimCentre,&g_aimDirection,0);
            }
        } else if(visual) {
            visual->SetPosition(&g_aimCentre,false);
            if(g_abilityTargetShape==2) visual->vf1C0(&g_aimDirection);
        }
        savedThis->MarkAimedArea();
        return;
    } else {
        if(g_aimRing==-1) return;

        VfxManager::Get()->Remove(g_aimRing,false);
        g_aimRing=-1;
    }
    MarkAimedArea();
}



