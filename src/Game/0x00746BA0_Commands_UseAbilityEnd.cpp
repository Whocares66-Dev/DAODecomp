#include "CRules.h"  // verified class header (tools/adopt.py)
class CCCreature;
class CCObject;
class CastRecord;
class CCItem;
class EffectMatcherVector;

class CastRecord {
public:
    int ability;
    int pad4[0xe];
    unsigned int itemId;   // 0x3C
};

class CCCombatData {
public:
    int unk0;
    int attackTargetId;    // +4
};

namespace SmartData {
class Attribute {
public:
    int unk0;
    void* Get();
};
}

class CCCreature {
public:
    int pad0;
    SmartData::Attribute attr;   // +4
    char pad8[0xc60 - 8];
    CCCombatData* combatData;      // +0xC60
    bool InPartyByte();
    bool IsInCombat();
    CastRecord* GetCastRecord();
};

class EffectsHolder {
public:
    void RemoveMatchingEffects(EffectMatcherVector* matcherVector, bool includeProtected);
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature* GetCreature();
    virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void Play(int a, float b, float c, int d);
    char pad0[0x6c];
    EffectsHolder effects;       // +0x70
};

class CGameEffect;
struct EffectMatcher {
    typedef bool (__stdcall *Fn)(CGameEffect*, int);
    Fn fn;
    int arg;
    bool flag;
    static bool __stdcall AbilityIs(CGameEffect*, int);
    static bool __stdcall VfxIs(CGameEffect*, int);
};

namespace std { template<class T> class vector { public: int pad[4]; void _Tidy(); ~vector() { _Tidy(); } }; }
class EffectMatcherVector {
public:
    std::vector<void*> data;
    EffectMatcherVector(unsigned int count);

    void PushBack(EffectMatcher* m);
};

class Core {
public:
    int pad0[1];
    int begin;
    int end;
    template<class T> void VectorRemoveValue(T value);
};

class CCItem {
public:
    char pad0[0x6ec];
    Core reservations;                    // +0x6EC
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CDataArrays {
public:
    int GetInteger(unsigned int index);
};

class CCommand {
public:
    int unk0;
    CDataArrays* data;           // +4
};


extern CRules* g_rules;

class FormPackage {
public:
    static void __cdecl ReleaseForAbility(int ability);
};

int __cdecl GetAbilityType(unsigned int ability, int hint);

class Commands {
public:
    char pad0[0x50];
    int unk50;
    int EndShared(void* command, void* object);
    void UseAbilityEnd(void* param_1, CCObject* param_2);
};

// FUNCTION: 0x00746BA0
void Commands::UseAbilityEnd(void* param_1, CCObject* param_2)
{
    CCObject* object = param_2;
    register CCCreature* creature = object->GetCreature();
    if (creature != 0) {
        int state = *(volatile int*)&unk50;
        if (state != 1) {
            unsigned int row = ((CCommand*)param_1)->data->GetInteger(0);
            int vfx = 0;
            if (g_rules != 0) {
                g_rules->GetInt(1, row, 0x2b6bdc9f, &vfx);
                if (vfx != 0) {
                    EffectMatcherVector vec(0);
                    EffectMatcher m;
                    m.fn = EffectMatcher::AbilityIs;
                    m.arg = row;
                    m.flag = false;
                    vec.PushBack(&m);
                    m.arg = vfx;
                    m.fn = EffectMatcher::VfxIs;
                    m.flag = false;
                    vec.PushBack(&m);
                    object->effects.RemoveMatchingEffects(&vec, false);
                }
            }
            CastRecord* rec = creature->GetCastRecord();
            if (GetAbilityType(rec->ability, 0) == 4) {
                CCItem* item = g_clientExoApp->GetItemById(rec->itemId);
                if (item != 0) {
                    void* v = creature->attr.Get();
                    item->reservations.VectorRemoveValue<void*>((void*)&v);
                }
            }
            object->Play(1, 1.0f, -2.0f, 1);
            FormPackage::ReleaseForAbility(row);
        }
        if (creature->InPartyByte()) {
            if (!creature->IsInCombat()) {
                creature->combatData->attackTargetId = -1;
            }
        }
    }
    EndShared(param_1, object);
}
