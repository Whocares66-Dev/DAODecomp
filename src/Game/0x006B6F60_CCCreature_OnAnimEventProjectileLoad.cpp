// Candidate for 0x006B6F60 CCCreature::OnAnimEventProjectileLoad. Check: python tools/daocheck.py <this file>

#include <xmmintrin.h>
#include <intrin.h>
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "CastRecord.h"  // verified class header (tools/adopt.py)
#include "AttackRecord.h"  // verified class header (tools/adopt.py)
#include "CProjectileManager.h"
// These older headers carry private, incompatible container and record sketches.
// Keep those incidental declarations distinct from the canonical declarations above.
#include "AttackRecordList.h"
#define vector EffectsVector
#define CDataArrays DataArraysBase
#include "SEffectsHolder.h"
#undef CDataArrays
#undef vector
#pragma intrinsic(_ReadWriteBarrier)

struct Vec3 { float x, y, z; };

// Interfaces not yet exposed by the adopted headers.
class CDataArrays : public DataArraysBase {
public:
    int GetObject(unsigned int);
    int GetInteger(unsigned int);
    Vec3* GetVector(unsigned int);
};
class CCObject;
// This unit still declares its own views of the creature, its command and the attribute template (one parameter):
// moving it onto include/CCCreature.h, CProjectile.h and the real SmartData::Attribute is the CCCreature cluster's
// job (CCCreature.h lacks equipment +0xBE0, GetLookAt 0x0069E9D0, GetMainHandAttackRecord 0x006A0160, GetCastRecord
// 0x006A0180, RaiseAbilityImpact 0x006AF430; the command is typed as a CCItem here).
namespace SmartData { template<class T> class Attribute { public: int unk0[4]; T Get(); }; }
class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int);
    char pad0[0x104];
    CProjectileManager* projectileManager;  // +0x104
};
extern CClientExoApp* g_clientExoApp;
// The projectile's fields this unit writes (include/CProjectile.h has them all, on the real CCObject).
class CProjectile {
public:
    char pad0[4];
    SmartData::Attribute<unsigned int> objectId;  // +0x4
    char pad14[0x4A4 - 0x14];
    int projectileRow;                            // +0x4A4
    char pad4A8[0x4B8 - 0x4A8];
    bool fromAbility;                             // +0x4B8
    char pad4B9[0x4C0 - 0x4B9];
    unsigned int targetId;                        // +0x4C0
};

class CCItem;
namespace std { template<> void list<CCItem*>::push_back(CCItem* const& value); }  // 0x00698C30

class CCItem;
class CCObject;
class CCCreature;
class CDataArrays;
class CRules;
class CClientExoApp;
class CProjectile;
class CProjectileManager;
class AttackRecord;
class AttackRecordList;
class CastRecord;
class CastRecordHolder;
class LookAt;
class ScriptVariableTable;
class SlotItemLocation;
class Equipment;

class SlotItemLocation { public: CCItem* ItemIn(int slot); };
class Equipment { public: char pad0[0x24]; SlotItemLocation slots; };

class ScriptVariableTable { public: __declspec(noalias) int ForScript_GetLocalInt(void* key); };

class CCItem {
public:
    char pad0[2];
    unsigned char type;               // +0x2
    char pad3;
    CDataArrays* data;                // +0x4
    char pad8[0x2E0 - 8];
    ScriptVariableTable scriptVars;   // +0x2E0
    char pad2E1[0x464 - 0x2E1];
    unsigned short id;                // +0x464
    void BuildOnHitEvents(void* events, AttackRecord* ar, int value);
};



extern CRules* g_rules;


class CastRecordHolder { public: CastRecord* Get(); };

class LookAt {
public:
    char pad0[0xB];
    unsigned char shotFollowEyes;     // +0xB
    unsigned char shotFollowHead;     // +0xC
    unsigned char shotFollowBody;     // +0xD
    unsigned char shotLoaded;         // +0xE
};



// g_clientExoApp is declared by CProjectileManager.h.


class CCObject {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual CCArea* GetArea();            // slot 40 (+0xA0)

    SmartData::Attribute<int> field_0x4;   // +0x4
    char pad14[0x70 - 0x14];
    char effects[8];                       // +0x70, abstract SEffectsHolder subobject
    char pad78[0x120 - 0x78];
    float position[4];                       // +0x120

    CCItem* GetCurrentCommand();
    std::list<CCItem*>* GetProjectileQueue();
};

struct ScriptKey { CCObject* obj; int id; };

class CCCreature : public CCObject {
public:
    char pad130[0xBE0 - 0x130];
    SmartData::Attribute<Equipment*> equipment;   // +0xBE0
    LookAt* GetLookAt();
    int* GetMainHandAttackRecord();
    CastRecord* GetCastRecord();
    void RaiseAbilityImpact(void* event);
    void OnAnimEventProjectileLoad();
};

// FUNCTION: 0x006B6F60
void CCCreature::OnAnimEventProjectileLoad()
{
    struct { unsigned short unused; volatile unsigned char local42; unsigned char type; } flags;
    struct RuleValues {
        int local40;
        unsigned int gate;
        int local38;
        float range;
        int local30;
        union { ScriptKey key; unsigned int baseItem; CCObject* target; } value;
        CCItem* zz_cmd;
    } state;
    __m128 pos;
    Equipment* eq;
    CCItem* slot0;
    CCItem* __restrict slot2;
    CProjectile* __restrict proj;
    AttackRecord* ar;
    int* mh;
    int* mh2;
    CastRecord* cr;
    Vec3* v;
    int found;
    unsigned int row;
    unsigned int objId;
    CCArea* area;
    CProjectileManager* pm;
    LookAt* la;

    state.zz_cmd = GetCurrentCommand();
    if (state.zz_cmd == 0)
        return;
    flags.type = state.zz_cmd->type;
    if (flags.type != 1 && flags.type != 0x19)
        return;
    state.range = 0.0f;
    state.local40 = 0;
    state.local30 = 0;
    state.value.baseItem = 0;
    state.local38 = 0;
    flags.local42 = 0;
    if (flags.type == 1) {
        eq = equipment.Get();
        slot0 = eq->slots.ItemIn(0);
        if (slot0 != 0)
            g_rules->GetFloat(6, slot0->id, 0xfa66b18d, &state.range);
    } else {
        if (flags.type != 0x19)
            return;
        row = state.zz_cmd->data->GetInteger(0);
        state.gate = 0;
        g_rules->GetInt(1, row, 0xd97c90c5, (int*)&state.gate);
        if ((state.gate & 1) == 0) {
            g_rules->GetInt(1, row, 0x15032bb, &state.local40);
            g_rules->GetInt(1, row, 0xc4d9fed5, &state.local38);
            goto LAB_709f;
        }
    }
    flags.local42 = 1;
    eq = equipment.Get();
    slot2 = eq->slots.ItemIn(2);
    if (slot2 != 0) {
        g_rules->GetInt(6, slot2->id, 0x15032bb, &state.local40);
        eq = equipment.Get();
        slot0 = eq->slots.ItemIn(0);
        if (slot0 != 0) {

            state.value.key.obj = 0;
            state.value.key.id = 0xe;
            found = slot0->scriptVars.ForScript_GetLocalInt(&state.value.key);
            if (found != 0)
                state.local40 = found;
        }

        state.value.key.obj = 0;
        state.value.key.id = 0xa;
        state.local30 = slot2->scriptVars.ForScript_GetLocalInt(&state.value.key);
        state.value.baseItem = slot2->id;
    }
LAB_709f:
    if (state.local40 != 0) {
    proj = g_clientExoApp->projectileManager->NewProjectile();
    *reinterpret_cast<int*>((char*)proj + 0x4bc) = field_0x4.Get();
    *reinterpret_cast<int*>((char*)proj + 0x4b4) = state.local38;
    _ReadWriteBarrier();
    int projectileLocal = state.local30;
    *reinterpret_cast<float*>((char*)proj + 0x4f0) = state.range;
    proj->fromAbility = (flags.type == 0x19);
    _ReadWriteBarrier();
    int projectileRow = state.local40;
    unsigned int projectileBase = state.value.baseItem;
    proj->projectileRow = projectileRow;
    unsigned char projectileFlag = flags.local42;
    _ReadWriteBarrier();
    *reinterpret_cast<int*>((char*)proj + 0x4ac) = projectileLocal;
    CCItem* command = state.zz_cmd;
    _ReadWriteBarrier();
    *reinterpret_cast<CCObject**>((char*)proj + 0x4b0) = (CCObject*)projectileBase;
    *reinterpret_cast<unsigned char*>((char*)proj + 0x4ba) = projectileFlag;
    _ReadWriteBarrier();

    objId = command->data->GetObject(0);
    CCObject* target = g_clientExoApp->GetObjectById(objId);
    CDataArrays* commandData = state.zz_cmd->data;
    state.value.target = target;
    v = commandData->GetVector(0);
    pos.m128_f32[0] = v->x;
    pos.m128_f32[1] = v->y;
    pos.m128_f32[2] = v->z;
    if (state.value.target != 0 && !static_cast<unsigned char>(reinterpret_cast<SEffectsHolder*>(state.value.target->effects)->IsActive())) {
        pos = _mm_load_ps(state.value.target->position);
        objId = 0xffffffff;
    }
    proj->targetId = objId;
    *reinterpret_cast<__m128*>((char*)proj + 0x4e0) = pos;

    if (flags.type == 1) {
        ar = reinterpret_cast<AttackRecord*>(reinterpret_cast<AttackRecordList*>((char*)proj + 0x488)->Get(0));
        mh = GetMainHandAttackRecord();
        ar->unk0 = mh[0];
        ar->targetId = mh[1];
        ar->effectId = mh[2];
        mh2 = GetMainHandAttackRecord();
        mh2[1] = -1;
        mh2[2] = -1;
        mh2[0] = 0;
        eq = equipment.Get();
        state.zz_cmd = eq->slots.ItemIn(2);
        if (state.zz_cmd != 0)
            state.zz_cmd->BuildOnHitEvents((char*)proj + 0x4f8, ar, field_0x4.Get());
    } else if (flags.type == 0x19) {
        cr = ((CastRecordHolder*)((char*)proj + 0x488))->Get();
        cr->operator=(GetCastRecord());
        GetCastRecord()->Reset();
    }

    state.zz_cmd = (CCItem*)proj->objectId.Get();
    std::list<CCItem*>* queue = GetProjectileQueue();
    queue->push_back(state.zz_cmd);
    la = GetLookAt();
    la->shotFollowEyes = 0;
    la->shotFollowHead = 0;
    la->shotFollowBody = 1;
    GetLookAt()->shotLoaded = 1;
    pm = g_clientExoApp->projectileManager;
    area = GetArea();
    pm->AddProjectile(proj, area);
    }
    else if (flags.type == 0x19)
        RaiseAbilityImpact(0);
}
