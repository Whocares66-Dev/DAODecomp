#include "VC8StringOperations.h"
#pragma strict_gs_check(on)
#include <windows.h>
#include "GUI/PrintToLogWindowMessage.h"  // verified class header (tools/adopt.py)

// The verified string header omits the default constructor at 0x004C0D90.
// Inherit its layout and destructor, and bind only that omitted entry.
class FUN_004C0D90 : public std::wstring {
public:
    FUN_004C0D90();
};
#pragma comment(linker, "/alternatename:??0FUN_004C0D90@@QAE@XZ=??0wstring@std@@QAE@XZ")

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class CVirtualMachine {
public:
    int StackPopString(std::wstring* s);
};

extern CVirtualMachine* g_VirtualMachine;

class CClientExoAppData {
public:
    char pad[0x158];
    void* guiSystem; __forceinline void* GetGUI() { return guiSystem; }
};

class CClientExoApp {
public:
    CClientExoAppData CClientExoApp_data;
};

extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int PRINTTOLOGWINDOW(int id, int nArgs);
};

// FUNCTION: 0x006D4230
int ClientScriptCommand::PRINTTOLOGWINDOW(int id, int nArgs)
{
    FUN_004C0D90 text;
    if (g_VirtualMachine->StackPopString(&text) == 0)
        return -0x27f;
    FUN_004C0D90 logType;
    if (nArgs >= 2) {
        if (g_VirtualMachine->StackPopString(&logType) == 0)
            return -0x27f;
    }
    Messages::Send(&GUI::PrintToLogWindowMessage(text, logType, true), g_clientExoApp->CClientExoApp_data.GetGUI());
    return 0;
}
