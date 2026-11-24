#include <windows.h>

#include <LocString.h>


class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int GetPlaceableById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLACEABLEPOPUPTEXT(int, int);
};

// FUNCTION: 0x0065F2E0
int ScriptCommand::GETPLACEABLEPOPUPTEXT(int, int)
{
    ECBase::ECString text;
    unsigned int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int placeable = g_clientExoApp->GetPlaceableById(obj);
    if (placeable != 0) {
        LocString* ls = (LocString*)(placeable + 0x5b8);
        text = *(const ECBase::ECString*)ls->GetText();
    }
    if (g_pVirtualMachine->StackPushString(&text) == 0)
        return -638;
    return 0;
}
