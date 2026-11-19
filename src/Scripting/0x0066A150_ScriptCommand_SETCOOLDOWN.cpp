#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CCCreatureStats;

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CCCreatureStats {
public:
    void SetCooldown(int ability, float duration, void* tag);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopInteger(int* out);
    int StackPopFloat(float* out);
    int StackPopString(std::wstring* out);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCOOLDOWN(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066A150
int ScriptCommand::SETCOOLDOWN(int, int argc)
{
    int obj;
    int ability;
    float duration;
    obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    ability = 0;
    if (g_pVirtualMachine->StackPopInteger(&ability) == 0)
        return -639;
    duration = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&duration) == 0)
        return -639;
    std::wstring tag;
    if (argc >= 4) {
        if (g_pVirtualMachine->StackPopString(&tag) == 0)
            return -639;
    }
    int creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0) {
        CCCreatureStats* stats = ((SmartData::Attribute*)((char*)creature + 0x7c4))->Get();
        stats->SetCooldown(ability, duration, &tag);
    }
    return 0;
}
