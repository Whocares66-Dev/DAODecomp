#include <windows.h>

#define STDWSTRING_GS_BUFFER
#include <LocString.h>


class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushString(std::wstring* s);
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
    std::wstring text;
    unsigned int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int placeable = g_clientExoApp->GetPlaceableById(obj);
    if (placeable != 0) {
        LocString* ls = (LocString*)(placeable + 0x5b8);
        text = (const wchar_t*)ls->GetText();
    }
    if (g_pVirtualMachine->StackPushString(&text) == 0)
        return -638;
    return 0;
}
