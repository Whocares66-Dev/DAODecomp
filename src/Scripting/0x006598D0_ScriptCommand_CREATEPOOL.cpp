#include <windows.h>
#include <new>

namespace std {
class wstring {
public:
    char pad[0x1c];
    wstring();
    ~wstring();
};
}

class CResRef {
public:
    CResRef() {}
    char pad[0x41];
    __declspec(nothrow) CResRef(std::wstring* wstring);
};



class CCArea {
public:
    bool CreatePool(CResRef* name, unsigned int size);
};

class CClientExoApp {
public:
    CCArea* GetControlledCreatureArea();
};

class CVirtualMachine {
public:
    int StackPopResource(std::wstring* value);
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CREATEPOOL(int, int);
};

// FUNCTION: 0x006598D0
int ScriptCommand::CREATEPOOL(int, int)
{
    struct { char pad[3]; char name[0x41]; std::wstring s; } locals;
    bool created = false;
    if (g_pVirtualMachine->StackPopResource(&locals.s) == 0)
        return -639;
    int size = 0;
    if (g_pVirtualMachine->StackPopInteger(&size) == 0)
        return -639;
    CCArea* area = g_clientExoApp->GetControlledCreatureArea();
    if (area != 0) {
        new (locals.name) CResRef(&locals.s);
        created = area->CreatePool((CResRef*)locals.name, size);
    }
    if (g_pVirtualMachine->StackPushInteger(created) == 0)
        return -638;
    return 0;
}








