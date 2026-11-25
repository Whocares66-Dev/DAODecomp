#include "CClientExoApp.h"
#include "GUI/DialogBoxClosedMessage.h"  // verified class header (tools/adopt.py)

namespace Messages {
bool Send(void* param_1, void* param_2);
}

// FUNCTION: 0x005DAD90
bool CClientExoApp::HandleMessage_LoadModuleSkipUnauthorizedMessage(const ::LoadModuleSkipUnauthorizedMessage& message)
{
    void* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        GUI::DialogBoxClosedMessage msg;
        Messages::Send(&msg, gui);
    }
    if (moduleName.size() != 0) {
        field_0x299 = true;
        LoadModule(moduleName, 0);
    }
    return true;
}
