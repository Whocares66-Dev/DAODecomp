#include "SmartData/Attribute.h"
#include <windows.h>
#include <xmmintrin.h>
#include "CScriptLocation.h"  // verified class header (tools/adopt.py)
#include "CGameObject.h"  // verified class header (tools/adopt.py)

// The original releases the location through this out-of-line cleanup routine.
extern "C" void __fastcall FUN_005BDCF0(CScriptLocation* location);

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushEngineStructure(int, void*);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETLOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065B2A0
int ScriptCommand::GETLOCATION(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CScriptLocation* loc = new CScriptLocation();
    CGameObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        loc->area = *(int*)((char*)obj + 0x254);
        *(__m128*)&loc->position = *(__m128*)((char*)obj + 0x120);
        *(__m128*)&loc->orientation = *(__m128*)((char*)obj + 0x130);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(1, loc) == 0)
        return -638;
    if (loc != 0) {
        FUN_005BDCF0(loc);
        operator delete(loc);
    }
    return 0;
}
