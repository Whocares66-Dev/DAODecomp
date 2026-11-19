#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

class CCItem {
public:
    int pad0[0x4a8 / 4];
    unsigned int wearerId;
    bool AddProperty(int propertyId, int power, int effectId, int vfxId);
};

class CCCreature {
public:
    void ForScript_AddItemProperty(CCItem* item, int propertyId, int power);
};

class CClientExoApp {
public:
    void* GetItemById(unsigned int id);
    int GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ADDITEMPROPERTY(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00665290
int ScriptCommand::ADDITEMPROPERTY(int, int)
{
    int obj = -1;
    int b = 0;
    int c = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;
    CCItem* item = (CCItem*)g_clientExoApp->GetItemById((unsigned int)obj);
    if (item != 0 && b > 0 && c > 0) {
        unsigned int wearer = item->wearerId;
        CCCreature* cr = (CCCreature*)g_clientExoApp->GetCreatureById(wearer);
        if (cr != 0) {
            cr->ForScript_AddItemProperty(item, b, c);
            return 0;
        }
        item->AddProperty(b, c, -1, -1);
    }
    return 0;
}
