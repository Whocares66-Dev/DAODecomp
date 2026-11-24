#include <windows.h>
#include "ResRef.h"  // verified class header (tools/adopt.py)
#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();





class CCCreatureStats;

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get() throw();
};
}

class CCCreatureStats {
public:
    void SetQuickslot(int slot, int ability, std::wstring tag, ResRef res);
};

class CCCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute stats;
    __forceinline CCCreatureStats* GetStats() { return stats.Get(); }
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopInteger(int* out);
    int StackPopString(std::wstring* out);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETQUICKSLOT(int, int);
};

// FUNCTION: 0x0066B690
int ScriptCommand::SETQUICKSLOT(int, int argc)
{
    int obj = -1;
    int slot = -1;
    int ability = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&slot) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&ability) == 0)
        return -639;
    std::wstring tag;
    if (argc > 3) {
        if (g_pVirtualMachine->StackPopString(&tag) == 0)
            return -639;
    }
    CCCreature* creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0) {
        ResRef r;
        creature->GetStats()->SetQuickslot(slot, ability, tag, r);
    }
    return 0;
}
