#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

class CObjectInfo {
public:
    char pad0[0x478];
    int field478;
};

class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int STOREGETMAXBUYPRICE(int, int);
};

// FUNCTION: 0x0065A9F0
int ScriptCommand::STOREGETMAXBUYPRICE(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int value = -1;
    CGameObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        CObjectInfo* info = reinterpret_cast<CObjectInfo* (__thiscall*)(CGameObject*)>((*reinterpret_cast<void***>(obj))[20])(obj);
        if (info != 0)
            value = info->field478;
    }
    return (g_pVirtualMachine->StackPushInteger(value) != 0) ? 0 : -638;
}
