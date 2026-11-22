

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class CCCombatData {
public:
    unsigned char WeaponsDrawn();
};

class CCParty {
public:
    bool IsPerceivingHostiles();
};

class CCCreatureStats {
public:
    int CountAbilities(unsigned int type, int guiType);
};

#include "SEffectsHolder.h"

class CCCreature;

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void* vf0C();
    virtual CCCreature* vf10();
    virtual void* vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void* vf24();
    char pad0[0x6c];
    char pad1[0x42c - 0x70];
    unsigned char interactive;
};

class CCCreature {
public:
    char pad0[0x70];
    char pad1[0x7c4 - 0x70];
    SmartData::Attribute stats;
    char pad2[0x7f0 - 0x7c5];
    int stealthMode;
    char pad3[0xb94 - 0x7f4];
    int trackable;
    char pad4[0xc60 - 0xb98];
    CCCombatData* combatData;
    CCParty* GetParty();
    int GetWeaponStyle();
    bool IsPerceivingHostiles();
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GetObjectProperty(int, int);
};

__forceinline bool TryGetObjectProperty(CCObject* obj, int propertyId, int& result)
{
    switch (propertyId) {
    case 0x8d: result = (unsigned char)((SEffectsHolder*)((char*)obj+0x70))->IsActive() != 0; return true;
    case 0xc0: result = ((SEffectsHolder*)((char*)obj+0x70))->GetEffectsFlags(); return true;
    case 0x2a5: result = obj->interactive != 0; return true;
    }
    return false;
}

__forceinline bool TryGetCreatureProperty(CCCreature* creature, int propertyId, const int& first, const int& second, int& result)
{
    if (creature == 0)
        return false;
    switch (propertyId) {
    case 0xa0:
        if (creature->combatData) result = creature->combatData->WeaponsDrawn();
        return true;
    case 0xa4: result = creature->IsPerceivingHostiles(); return true;
    case 0xa5: {
        CCParty* party = creature->GetParty();
        if (party) result = party->IsPerceivingHostiles();
        return true;
    }
    case 0x146: result = ((SEffectsHolder*)((char*)creature+0x70))->HasTopDeathEffect(first > 0); return true;
    case 0x162: result = creature->GetWeaponStyle(); return true;
    case 0x267: {
        CCCreatureStats* stats = (CCCreatureStats*)creature->stats.Get();
        result = stats->CountAbilities(first, second); return true;
    }
    case 0x2f7: result = creature->stealthMode; return true;
    case 0x2fd: result = creature->trackable; return true;
    }

    return false;
}

// FUNCTION: 0x00668A20
int ScriptCommand::GetObjectProperty(int propertyId, int argc)
{
    unsigned int objectId;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    int first = -1;
    if (argc > 1 && g_pVirtualMachine->StackPopInteger(&first) == 0)
        return -639;
    int second = -1;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&second) == 0)
        return -639;

    int result = 0;
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    CCCreature* creature = 0;
    void* p = 0;
    if (obj == 0)
        goto push;
    if (TryGetObjectProperty(obj, propertyId, result)) goto push;
    if (TryGetCreatureProperty(obj->vf10(), propertyId, first, second, result)) goto push;

slot14:
    p = obj->vf14();
    if (p != 0) {
        switch (propertyId) {
        case 0xbe: result = ((SmartData::Attribute*)((char*)p+0x660))->Get(); goto push;
        case 0x127: result = *((char*)p+0x4b0) != 0; goto push;
        case 0x170: result = ((SmartData::Attribute*)((char*)p+0x610))->Get(); goto push;
        case 0x281: result = *((char*)p+0x4b1) != 0; goto push;
        case 0x286: result = ((SmartData::Attribute*)((char*)p+0x5e0))->Get(); goto push;
        }
    }

    p = obj->vf24();
    if (p != 0) {
        switch (propertyId) {
        case 0x19b:
            result = *(int*)((char*)p + 0x644);
            goto push;
        case 0x19d:
            result = *(int*)((char*)p + 0x648);
            goto push;
        }
    }
    p = obj->vf0C();
    if (p != 0 && propertyId == 0x14e)
        result = *(int*)((char*)p + 0x4dc);
push:
    int pushed = g_pVirtualMachine->StackPushInteger(result);
    return pushed != 0 ? 0 : -638;
}
