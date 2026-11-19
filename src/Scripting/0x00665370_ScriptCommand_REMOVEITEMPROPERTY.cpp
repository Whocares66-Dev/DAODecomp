#include <windows.h>

class CCItem {
public:
    int pad0[0x4a8 / 4];
    unsigned int wearerId;
    void RemoveProperty(int propertyId);
};

class CCCreature {
public:
    void ForScript_RemoveItemProperty(CCItem* item, int propertyId);
};

class CClientExoApp {
public:
    CCItem* GetItemById(unsigned int id);
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int REMOVEITEMPROPERTY(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00665370
int ScriptCommand::REMOVEITEMPROPERTY(int, int)
{
    unsigned int objectId = 0xffffffff;
    int propertyId = 0;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&propertyId) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(objectId);
    if (item != 0) {
        CCCreature* creature = g_clientExoApp->GetCreatureById(item->wearerId);
        if (creature != 0) {
            creature->ForScript_RemoveItemProperty(item, propertyId);
            return 0;
        }
        item->RemoveProperty(propertyId);
    }
    return 0;
}
