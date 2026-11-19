#include <windows.h>

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class WorldTimer {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual double GetTotalSeconds();
};

class CClientExoApp {
public:
    int pad0[0x35];
    WorldTimer* worldTimer;
};

extern CClientExoApp* g_clientExoApp;

int _ftol2_sse();

class ScriptCommand {
public:
    int GETTIME(int, int);
};

// FUNCTION: 0x00653C50
int ScriptCommand::GETTIME(int, int)
{
    int t = 0;
    if (g_clientExoApp != 0) {
        WorldTimer* w = g_clientExoApp->worldTimer;
        if (w != 0)
            t = (int)w->GetTotalSeconds();
    }
    int r = g_pVirtualMachine->StackPushInteger(t);
    return r != 0 ? 0 : -0x27e;
}
