// Candidate for 0x006B6F60 CCCreature::OnAnimEventProjectileLoad. Check: python tools/daocheck.py <this file>

#include <xmmintrin.h>
#include <intrin.h>
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "CastRecord.h"  // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadWriteBarrier)

struct Vec3 { float x, y, z; };

namespace SmartData {
template<class T> class Attribute { public: T Get(); };
}

namespace std { template<class T> class list { public: void push_back(const T& value); }; }
class CCItem;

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

class CDataArrays {
public:
    int GetObject(unsigned int index);
    int GetInteger(unsigned int index);
    Vec3* GetVector(unsigned int index);
};


extern CRules* g_rules;

class AttackRecord { public: int result; int targetId; int effectId; };
class AttackRecordList { public: AttackRecord* Get(unsigned int index); };

class CastRecordHolder { public: CastRecord* Get(); };

class LookAt {
public:
    char pad0[0xB];
    unsigned char shotFollowEyes;     // +0xB
    unsigned char shotFollowHead;     // +0xC
    unsigned char shotFollowBody;     // +0xD
    unsigned char shotLoaded;         // +0xE
};

class CProjectile {
public:
    char pad0[4];
    SmartData::Attribute<int> field_0x4;   // +0x4
    char pad5[0x488 - 5];
    AttackRecordList attackList;           // +0x488 (a CastRecordHolder on the other path)
    char pad489[0x4A4 - 0x489];
    int unk4a4;
    char pad4a8[4];
    int unk4ac;
    CCObject* unk4b0;
    int unk4b4;
    bool unk4b8;
    char pad4b9;
    unsigned char unk4ba;
    char pad4bb[0x4BC - 0x4BB];
    int unk4bc;
    unsigned int unk4c0;
    char pad4c4[0x4E0 - 0x4C4];
    __m128 pos4e0;                         // +0x4E0
    float unk4f0;
    char pad4f4[4];
    char onHit[0x20];                      // +0x4F8
    CProjectile* New();
};

class CProjectileManager {
public:
    void AddProjectile(void* projectile, void* area);
};

class CClientExoApp {
public:
    char pad0[0x104];
    CProjectileManager* projectileManager;   // +0x104
    CCObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class SEffectsHolder {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26();
    virtual unsigned char IsActive();   // slot 27 (+0x6C)
};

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
    virtual void* GetArea();            // slot 40 (+0xA0)

    SmartData::Attribute<int> field_0x4;   // +0x4
    char pad5[0x70 - 5];
    SEffectsHolder effects;                // +0x70
    char pad74[0x120 - 0x74];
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
    void* area;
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
    proj =((CProjectile*)g_clientExoApp->projectileManager)->New();
    proj->unk4bc = field_0x4.Get();
    proj->unk4b4 = state.local38;
    _ReadWriteBarrier();
    int projectileLocal = state.local30;
    proj->unk4f0 = state.range;
    proj->unk4b8 = (flags.type == 0x19);
    _ReadWriteBarrier();
    int projectileRow = state.local40;
    unsigned int projectileBase = state.value.baseItem;
    proj->unk4a4 = projectileRow;
    unsigned char projectileFlag = flags.local42;
    _ReadWriteBarrier();
    proj->unk4ac = projectileLocal;
    CCItem* command = state.zz_cmd;
    _ReadWriteBarrier();
    proj->unk4b0 = (CCObject*)projectileBase;
    proj->unk4ba = projectileFlag;
    _ReadWriteBarrier();

    objId = command->data->GetObject(0);
    CCObject* target = g_clientExoApp->GetObjectById(objId);
    CDataArrays* commandData = state.zz_cmd->data;
    state.value.target = target;
    v = commandData->GetVector(0);
    pos.m128_f32[0] = v->x;
    pos.m128_f32[1] = v->y;
    pos.m128_f32[2] = v->z;
    if (state.value.target != 0 && !state.value.target->effects.IsActive()) {
        pos = _mm_load_ps(state.value.target->position);
        objId = 0xffffffff;
    }
    proj->unk4c0 = objId;
    proj->pos4e0 = pos;

    if (flags.type == 1) {
        ar = proj->attackList.Get(0);
        mh = GetMainHandAttackRecord();
        ar->result = mh[0];
        ar->targetId = mh[1];
        ar->effectId = mh[2];
        mh2 = GetMainHandAttackRecord();
        mh2[1] = -1;
        mh2[2] = -1;
        mh2[0] = 0;
        eq = equipment.Get();
        state.zz_cmd = eq->slots.ItemIn(2);
        if (state.zz_cmd != 0)
            state.zz_cmd->BuildOnHitEvents(proj->onHit, ar, field_0x4.Get());
    } else if (flags.type == 0x19) {
        cr = ((CastRecordHolder*)&proj->attackList)->Get();
        cr->operator=(GetCastRecord());
        GetCastRecord()->Reset();
    }

    state.zz_cmd = (CCItem*)proj->field_0x4.Get();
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
