extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

class CAppearance {
public:
    void SetSlotHeraldry(unsigned char slot, unsigned char value);
    static unsigned char SlotOfInventorySlot(unsigned int inventorySlot);
};

class CCCreature {
public:
    char pad0[0x7b0];
    CAppearance* appearance;
    void SetAppearance(CAppearance* a, int b, int c, unsigned char d);
};

class CItem {
public:
    int unk0;
    int unk4;
    unsigned int GetEquippableSlots();
};

class CGameItem {
public:
    char pad0[0x440];
    CItem equip;
    unsigned int creatureId;
    char pad1[0x20];
    unsigned char slotByte;
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

namespace Items {
unsigned int MaskToSlot(unsigned int mask);
}

class ScriptCommand {
public:
    int SETITEMHERALDRY(int, int);
};

// FUNCTION: 0x0065D7D0
int ScriptCommand::SETITEMHERALDRY(int, int)
{
    int value;
    unsigned int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CGameItem* item = (CGameItem*)g_clientExoApp->GetItemById(obj);
    if (item == 0)
        return 0;
    item->slotByte = (unsigned char)value;
    unsigned int cid = item->creatureId;
    CClientExoApp* app = g_clientExoApp;
    _ReadWriteBarrier();
    CCCreature* creature = app->GetCreatureById(cid);
    if (creature == 0 || creature->appearance == 0)
        return 0;
    unsigned int slot = CAppearance::SlotOfInventorySlot(Items::MaskToSlot(item->equip.GetEquippableSlots()));
    creature->appearance->SetSlotHeraldry((unsigned char)slot, value);
    creature->SetAppearance(creature->appearance, 0, 1, 0);
    return 0;
}
