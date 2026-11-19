#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCObject {
public:
    void ForScript_RemoveCommandByIndex(unsigned short index);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int REMOVECOMMANDBYINDEX(int, int);
};

// FUNCTION: 0x0065C040
int ScriptCommand::REMOVECOMMANDBYINDEX(int, int)
{
    int index;
    unsigned int objectId;
    index = 0;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&index) == 0)
        return -638;
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
        obj->ForScript_RemoveCommandByIndex((unsigned short)index);
    return 0;
}
