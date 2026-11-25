#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

namespace std {

}

class Journal {
public:
    void BuildChanterBoard(int);
};

#include "CClientExoApp.h"





namespace Messages {
    bool Send(void* param_1, void* param_2);
}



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
