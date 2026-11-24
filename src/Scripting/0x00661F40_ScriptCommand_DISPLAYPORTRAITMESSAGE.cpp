#include <windows.h>
#include "ECBase/ECString.h"
#include "GUI/InvokeCallbackMessage.h"  // verified class header (tools/adopt.py)

// The exe calls the pool string's reserve out of line (0x004C1ED0).
template<> void ECBase::PoolString::reserve(ECBase::PoolString::size_type);

// The constructor takes the names by address; the caller passes literals, so each is a temporary bound to the
// reference.

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class CVirtualMachine {
public:
    int StackPopObject(void** out);
    int StackPopString(ECBase::ECString* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int pad[0x158 / 4];
    void* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int DISPLAYPORTRAITMESSAGE(int, int);
};

// FUNCTION: 0x00661F40
int ScriptCommand::DISPLAYPORTRAITMESSAGE(int, int)
{
    void* obj = (void*)-1;
    ECBase::ECString s;
    int n = 0xffffff;
    if (g_pVirtualMachine->StackPopObject((void**)&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return -639;
    void* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        ECBase::ECString text;
        text.reserve(10);
        text.append((long)obj);
        text.append(L" ");
        text.append((unsigned long)n);
        text.append(L" ");
        text.append(s);
        Messages::Send(&GUI::InvokeCallbackMessage(L"Portraits", L"SharedLibrary.Portrait.DisplayPortraitMessage", text), gui);
    }
    return 0;
}
