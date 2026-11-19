#include <windows.h>

class CVirtualMachine {
public:
    int StackPopEngineStructure(int type, void** out);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class Stub {
public:
    void NoOp();
};

struct ECObject {
    char pad0[0x20];
    int field20;
};

namespace ECMemory {
    void operator_delete(void* p);
}

class ScriptCommand {
public:
    int GETAREAFROMLOCATION(int, int);
    int SETCONTROLLABLE(int, int);
    int SETROAMRADIUS(int, int);
    int GETITEMMATERIALPROGRESSION(int, int);
    int GETPREVIOUSCOMMAND(int, int);
    int GETBASEITEMTYPE(int, int);
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00650F90
int ScriptCommand::GETAREAFROMLOCATION(int, int)
{
    void* obj = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, &obj) == 0)
        return -639;
    int v = ((ECObject*)obj)->field20;
    if (g_pVirtualMachine->StackPushObject(v) == 0)
        return -638;
    if (obj == 0)
        return 0;
    Stub* s = (Stub*)obj;
    s->NoOp();
    ECMemory::operator_delete(s);
    return 0;
}
