#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPushString(std::wstring* s);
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
    std::wstring s(L"");
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&row) == 0)
        return -639;
    row = row - 1;
    void* e = PartyTactics::EntryOf(obj, row);
    if (e != 0)
        s = *(std::wstring*)((char*)e + 0x128);
    if (g_pVirtualMachine->StackPushString(&s) == 0)
        return -638;
    return 0;
}
