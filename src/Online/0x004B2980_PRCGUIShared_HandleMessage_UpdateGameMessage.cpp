#include "GUI/DialogBoxClosedMessage.h"  // verified class header (tools/adopt.py)
namespace Messages {

bool Send(void* param_1, void* param_2);
}

namespace GUI {

}

#include "CClientExoApp.h"



class PRCGUIShared { public: bool HandleMessage_UpdateGameMessage(void* message); };

// FUNCTION: 0x004B2980
bool PRCGUIShared::HandleMessage_UpdateGameMessage(void* message) {
    if (g_clientExoApp != 0) {
        void* sys = g_clientExoApp->guiSystem;
        if (sys != 0) {
            GUI::DialogBoxClosedMessage msg;
            Messages::Send(&msg, sys);
        }
    }
    return true;
}

