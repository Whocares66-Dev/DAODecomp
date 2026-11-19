#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCItem;

class ItemMove {
public:
    int pad[4];
    ~ItemMove() throw();
};

class CCCreature {
public:
    bool Equip(CCItem* item, int a, int b);
    unsigned char* Unequip(ItemMove* move, CCItem* item);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
    CCItem* GetItemById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    bool PopEquipSlotAndWeaponSet(int* a, int* b);
    int EquipOrUnequipItem(int, int);
};

// FUNCTION: 0x0065CDA0
int ScriptCommand::EquipOrUnequipItem(int param_2, int param_1)
{
    int local_70;
    int local_6c;
    int local_68;
    int local_64;
    int local_60[0x18];
    unsigned int uVar5 = 0;
    local_6c = 0;
    local_70 = -1;
    if (g_pVirtualMachine->StackPopObject(&local_68) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopObject(&local_64) == 0)
        return -0x27f;
    if (param_2 == 0x188) {
        if (!PopEquipSlotAndWeaponSet(&local_6c, &local_70))
            return -0x27f;
    }
    CCCreature* self = g_clientExoApp->GetCreatureById(local_68);
    if (self != 0) {
        CCItem* item = g_clientExoApp->GetItemById(local_64);
        if (item != 0) {
            if (param_2 == 0x188) {
                uVar5 = self->Equip(item, local_6c, local_70) & 0xff;
            } else {
                unsigned char* p = self->Unequip((ItemMove*)local_60, item);
                uVar5 = *p;
                ((ItemMove*)local_60)->~ItemMove();
            }
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(uVar5);
    return r != 0 ? 0 : -0x27e;
}
