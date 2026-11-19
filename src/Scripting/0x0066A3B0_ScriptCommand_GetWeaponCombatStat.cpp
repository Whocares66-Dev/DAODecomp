#include <windows.h>

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CCCreature {
public:
    int pad0[0x1f1];
    SmartData::Attribute stats;
    float GetWeaponCombatRating(int hand);
    int GetWeaponBaseDamage(int hand);
    float GetHandWeaponStrengthModifier(int hand);
    float GetHandWeaponArmourPenetration(void* target, int hand);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
    int StackPushFloat(float value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GetWeaponCombatStat(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066A3B0
int ScriptCommand::GetWeaponCombatStat(int which, int)
{
    float local_c = -0.1f;
    int value = -1;
    int local_8 = -1;
    int local_4 = -1;
    int local_10 = 1;
    int pushed;
    if (g_pVirtualMachine->StackPopObject(&local_8) == 0)
        return 0xfffffd81;
    CCCreature* self = (CCCreature*)g_clientExoApp->GetCreatureById(local_8);
    switch (which) {
    case 0x2b5:
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return 0xfffffd81;
        if (self != 0)
            local_c = self->GetWeaponCombatRating(local_10);
        break;
    case 699:
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return 0xfffffd81;
        if (self != 0)
            value = self->GetWeaponBaseDamage(local_10);
        pushed = g_pVirtualMachine->StackPushInteger(value);
        goto check;
    case 700:
        if (self != 0 && self->stats.Get() != 0)
            value = 0;
        pushed = g_pVirtualMachine->StackPushInteger(value);
        goto check;
    case 0x2bd:
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return 0xfffffd81;
        pushed = g_clientExoApp->GetCreatureById(0xffffffff);
        if (self != 0 && pushed != 0)
            local_c = self->GetHandWeaponStrengthModifier(local_10);
        break;
    case 0x2bf:
        if (g_pVirtualMachine->StackPopObject(&local_4) == 0)
            return 0xfffffd81;
        if (g_pVirtualMachine->StackPopInteger(&local_10) == 0)
            return 0xfffffd81;
        {
            void* target = (void*)g_clientExoApp->GetCreatureById(local_4);
            if (self != 0 && target != 0)
                local_c = self->GetHandWeaponArmourPenetration(target, local_10);
        }
        break;
    default:
        goto end;
    }
    pushed = g_pVirtualMachine->StackPushFloat(local_c);
check:
    if (pushed == 0)
        return 0xfffffd82;
end:
    return 0;
}
