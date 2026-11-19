#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class PartyTactics {
public:
    static int Of(int obj);
};

class Stub {
public:
    unsigned char GetByte_0xC();
};

class ScriptCommand {
public:
    int ISPARTYAIENABLED(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066AC60
int ScriptCommand::ISPARTYAIENABLED(int, int)
{
    int obj;
    int esi = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int tactics = PartyTactics::Of(obj);
    if (tactics != 0) {
        Stub* s = (Stub*)(tactics + 0x5c);
        esi = s->GetByte_0xC();
    }
    return g_pVirtualMachine->StackPushInteger(esi) != 0 ? 0 : -638;
}
