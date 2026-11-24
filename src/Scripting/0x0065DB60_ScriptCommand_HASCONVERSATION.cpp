#include "SmartData/Attribute.h"
#include <windows.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)

class CResRef {
public:
    int IsNotEmpty();
};

class CClientExoApp {
public:
    CGameObject* GetObjectById(unsigned int id);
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
    int HASCONVERSATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065DB60
int ScriptCommand::HASCONVERSATION(int, int)
{
    int result = 0;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CGameObject* go = g_clientExoApp->GetObjectById(obj);
    if (go != 0) {
        result = (reinterpret_cast<CResRef*>(reinterpret_cast<char*>(go) + 0x3d8)->IsNotEmpty() != 0);
    }
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return -638;
}
