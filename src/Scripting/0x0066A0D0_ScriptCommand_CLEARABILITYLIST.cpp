#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptBackend {
public:
    void ForScript_CharGen_ClearAbilityList(int n);
};

namespace SmartData {
class Attribute {
public:
    ::ScriptBackend* Get();
};
}

class ScriptCommand {
public:
    int CLEARABILITYLIST(int, int);
};

// FUNCTION: 0x0066A0D0
int ScriptCommand::CLEARABILITYLIST(int, int b)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int n = 0;
    if (b > 1 && g_pVirtualMachine->StackPopInteger(&n) == 0)
        return -639;
    int c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0) {
        SmartData::Attribute* a = (SmartData::Attribute*)((char*)c + 0x7c4);
        a->Get()->ForScript_CharGen_ClearAbilityList(n);
    }
    return 0;
}
