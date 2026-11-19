#include <windows.h>

class CScriptEvent {
public:
    char pad[0x4c];
    CScriptEvent(const CScriptEvent& other);
    virtual ~CScriptEvent();
};

class CProjectile {
public:
    char pad0[0x4f4];
    CScriptEvent* impactEvent;
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopEngineStructure(int a, CScriptEvent** out);
};

class CClientExoApp {
public:
    CProjectile* GetProjectileById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETPROJECTILEIMPACTEVENT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00661E50
int ScriptCommand::SETPROJECTILEIMPACTEVENT(int, int)
{
    unsigned int id = 0xffffffff;
    CScriptEvent* ev;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    ev = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &ev) == 0)
        return -639;
    CProjectile* p = g_clientExoApp->GetProjectileById(id);
    if (p != 0) {
        if (ev == 0)
            goto done;
        CScriptEvent* copy = new CScriptEvent(*ev);
        p->impactEvent = copy;
    }
done:
    if (ev != 0)
        delete ev;
    return 0;
}
