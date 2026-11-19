#include <windows.h>

class ThreatVector {
public:
    int unk0;
    int first;
    int last;
};

class ThreatOwner {
public:
    int pad0[3];
    ThreatVector threats;   // at +0xc
};

class CCreature {
public:
    int pad0[0xc60 / 4];
    ThreatOwner* owner;     // +0xc60
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETTHREATTABLESIZE(int, int);
};

// FUNCTION: 0x0066CBA0
int ScriptCommand::GETTHREATTABLESIZE(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int count = 0;
    CCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0) {
        ThreatVector* v = &c->owner->threats;
        int size;
        if (v->first == 0)
            size = 0;
        else
            size = (v->last - v->first) / 12;
        count = size;
    }
    return g_pVirtualMachine->StackPushInteger(count) ? 0 : -638;
}
