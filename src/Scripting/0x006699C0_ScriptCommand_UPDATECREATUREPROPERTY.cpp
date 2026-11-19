#include <windows.h>

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CCCreatureStats {
public:
    void AddModifier(unsigned int id, float value, int a3);
    void AddToCurrent(int property, float value, int flag);
};

class CCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute stats;
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
    int StackPopFloat(float* value);
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int UPDATECREATUREPROPERTY(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006699C0
int ScriptCommand::UPDATECREATUREPROPERTY(int, int)
{
    unsigned int obj;
    int prop;
    float val;
    int mode;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&prop) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&val) == 0)
        return -639;
    mode = 1;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -639;
    CCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c == 0)
        return 0;
    if (c->stats.Get() == 0)
        return 0;
    switch (mode) {
    case 4:
        ((CCCreatureStats*)c->stats.Get())->AddModifier(prop, val, 1);
        break;
    case 3:
        ((CCCreatureStats*)c->stats.Get())->AddToCurrent(prop, val, 1);
        break;
    }
    return 0;
}
