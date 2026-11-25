#include "CScriptEvent.h"
#include "ECBase/ECString.h"
#include "ScriptCommand.h"
#include <windows.h>







class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopInteger(int* out);
    int StackPopEngineStructure(int a, int** out);
    char pad0[0x64];
    int nestingLevel;
    char pad1[0x288 - 0x68];
    int scripts[0x240 * 16 / 4];
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
int rand();



// FUNCTION: 0x0065C580
int ScriptCommand::SETINDIVIDUALIMPACTAOEEVENT(int, int argc)
{
    
    int* location;
    int delay;
    int impact;
    int target;
    int source;
    delay = 0;
    if (g_pVirtualMachine->StackPopObject(&source) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&target) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&impact) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(1, &location) == 0)
        return -639;
    if (argc >= 5) {
        if (g_pVirtualMachine->StackPopInteger(&delay) == 0)
            return -639;
    }
    __declspec(align(16)) CScriptEvent* ev = new CScriptEvent();
    ev->type = 0x42a;
    ev->creator = this->selfId;
    CDataArrays* d = ev;
    d->SetInteger(0, impact);
    d->SetObject(1, target);
    d->SetObject(0, source);
    if (location != 0) {
        d->SetObject(2, location[8]);
        d->SetFloat(2, ((float*)location)[2]);
        d->SetFloat(1, ((float*)location)[1]);
        d->SetFloat(0, ((float*)location)[0]);
    }
    d->SetString(0, (ECBase::ECString *)(const ECBase::ECString*)((char*)g_pVirtualMachine->scripts + g_pVirtualMachine->nestingLevel * 0x240));
    AIMaster* ai = g_clientExoApp->aiMaster;
    if (ai != 0) {
        int t = this->selfId;
        
        ai->AddEventDeltaTime(0, rand() % 0x96 + delay, t, t, 0x1d, (int)d);
    }
    return 0;
}
