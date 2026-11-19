#include <windows.h>

struct Stub {
    int unk;
    char GetByte_0xC();
    void* GetAddress_0xC();
};

class PartyTactics {
public:
    char pad0[0x5c];
    Stub s5c;
    char pad1[0x6c - 0x60];
    Stub s6c;
    static PartyTactics* Of(int obj);
};

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETNUMTACTICS(int, int);
};

// FUNCTION: 0x0066D580
int ScriptCommand::GETNUMTACTICS(int, int)
{
    int value = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    PartyTactics* t = PartyTactics::Of(obj);
    if (t != 0 && t->s5c.GetByte_0xC() != 0) {
        int* p = (int*)t->s6c.GetAddress_0xC();
        int n = p[1] == 0 ? 0 : (p[2] - p[1]) >> 2;
        value = n;
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
