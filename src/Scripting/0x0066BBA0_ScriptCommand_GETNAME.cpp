#include <windows.h>

#include <LocString.h>


class Stub {
public:
    void* GetAddress_0xC();
};

class CCModule {
public:
    ECBase::ECString ForScript_GetName();
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
    unsigned int GetAreaById(unsigned int id);
    unsigned int GetModuleById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETNAME(int, int);
};

// FUNCTION: 0x0066BBA0
int ScriptCommand::GETNAME(int, int)
{
    int id = -1;
    ECBase::ECString result;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        Stub* s = (Stub*)(obj + 0xd4);
        result = *(ECBase::ECString*)((LocString*)s->GetAddress_0xC())->GetText();
    } else {
        unsigned int area = g_clientExoApp->GetAreaById(id);
        if (area != 0) {
            result = *(ECBase::ECString*)((LocString*)(area + 0x158))->GetText();
        } else {
            CCModule* mod = (CCModule*)g_clientExoApp->GetModuleById(id);
            if (mod != 0) {
                result = mod->ForScript_GetName();
            }
        }
    }
    if (g_pVirtualMachine->StackPushString(&result) == 0)
        return -638;
    return 0;
}
