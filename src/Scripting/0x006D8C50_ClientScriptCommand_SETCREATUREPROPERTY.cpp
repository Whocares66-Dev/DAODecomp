#include <windows.h>

class CCCreatureStats;

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CCCreatureStats {
public:
    void SetBase(unsigned int id, float value, int flag);
    void SetModifier(unsigned int id, float value, int flag);
    void SetCurrent(unsigned int id, float value, int flag);
};

class CCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute stats;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopInteger(int* out);
    int StackPopFloat(float* out);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int SETCREATUREPROPERTY(int commandId, int argumentCount);
};

// FUNCTION: 0x006D8C50
int ClientScriptCommand::SETCREATUREPROPERTY(int commandId, int argumentCount)
{
    unsigned int objId;
    int value;
    float f;
    int mode;
    if (g_VirtualMachine->StackPopObject(&objId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopFloat(&f) == 0)
        return -0x27f;
    mode = 1;
    if (g_VirtualMachine->StackPopInteger(&mode) == 0)
        return -0x27f;
    CCreature* c = g_clientExoApp->GetCreatureById(objId);
    if (c == 0)
        return 0;
    if (c->stats.Get() == 0)
        return 0;
    switch (mode) {
    case 1:
    case 2:
        c->stats.Get()->SetBase(value, f, 1);
        return 0;
    case 3:
        c->stats.Get()->SetCurrent(value, f, 1);
        return 0;
    case 4:
        c->stats.Get()->SetModifier(value, f, 1);
    }
    return 0;
}
