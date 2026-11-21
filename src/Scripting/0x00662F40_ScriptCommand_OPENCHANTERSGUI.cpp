#include <windows.h>
#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

namespace std {

}

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class Journal {
public:
    void BuildChanterBoard(int);
};

class CClientExoApp {
public:
    Journal* GetJournal();
    int pad0[0x158 / 4];
    void* guiSystem;
};

extern CClientExoApp* g_clientExoApp;



namespace Messages {
    bool Send(void* param_1, void* param_2);
}

class ScriptCommand {
public:
    int OPENCHANTERSGUI(int, int);
};

// FUNCTION: 0x00662F40
int ScriptCommand::OPENCHANTERSGUI(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    g_clientExoApp->GetJournal()->BuildChanterBoard(id);
    {
        SetFullScreenGUIMessage msg(L"Chanters");
        void* gs = g_clientExoApp->guiSystem;
        Messages::Send(&msg, gs);
    }
    return 0;
}
