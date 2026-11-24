#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

class CVirtualMachine {
public:
    int StackPopObject(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCSoundObject {
public:
    void Stop();
};

class ScriptCommand {
public:
    int SOUNDOBJECTSTOP(int, int);
};

// FUNCTION: 0x0065BD90
int ScriptCommand::SOUNDOBJECTSTOP(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CGameObject* o = (CGameObject*)g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        CCSoundObject* s = reinterpret_cast<CCSoundObject* (__thiscall*)(CGameObject*)>((*reinterpret_cast<void***>(o))[16])(o);
        if (s != 0) {
            s->Stop();
        }
    }
    return 0;
}
