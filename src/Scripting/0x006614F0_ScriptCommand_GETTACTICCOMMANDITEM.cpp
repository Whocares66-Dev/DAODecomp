#include <windows.h>
#include "ECBase/ECString.h"



class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_pVirtualMachine;

namespace PartyTactics {
void* __cdecl EntryOf(int id, int index);
}

class ScriptCommand {
public:
    int GETTACTICCOMMANDITEM(int, int);
};

// FUNCTION: 0x006614F0
int ScriptCommand::GETTACTICCOMMANDITEM(int, int)
{
    int row;
    int obj;
    ECBase::ECString s(L"");
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return -639;
    row = row - 1;
    void* e = PartyTactics::EntryOf(obj, row);
    if (e != 0)
        s = *(ECBase::ECString*)((char*)e + 0x128);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}
