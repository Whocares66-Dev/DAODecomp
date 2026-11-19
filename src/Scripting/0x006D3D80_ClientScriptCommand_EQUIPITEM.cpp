#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_VirtualMachine;

class CCItem;

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    void Equip(CCItem* item, int slot, int unk);
};

class ClientScriptCommand {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int EQUIPITEM(int id, int nArgs);
};

// FUNCTION: 0x006D3D80
int ClientScriptCommand::EQUIPITEM(int id, int nArgs)
{
    unsigned int creatureId;
    unsigned int itemId;
    int slot;
    if (g_VirtualMachine->StackPopObject(&creatureId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopObject(&itemId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&slot) == 0)
        return -0x27f;
    CCCreature* creature = (CCCreature*)g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0) {
        CCItem* item = (CCItem*)g_clientExoApp->GetItemById(itemId);
        if (item != 0)
            creature->Equip(item, slot, -1);
    }
    return 0;
}
