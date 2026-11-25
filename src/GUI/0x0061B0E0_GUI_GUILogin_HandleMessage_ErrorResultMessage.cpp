#include "GUI/GUILogin.h"
#include "GUI/DialogBoxClosedMessage.h"  // verified class header (tools/adopt.py)
namespace Messages {

bool Send(void* param_1, void* param_2);
}

namespace GUI {

}

#include "CClientExoApp.h"



namespace GUI {
}

// FUNCTION: 0x0061B0E0
bool GUI::GUILogin::HandleMessage_ErrorResultMessage(const ::ErrorResultMessage& messageRef)
{
    void* message = (void*)&messageRef;
    if (g_clientExoApp != 0) {
        void* sys = g_clientExoApp->guiSystem;
        if (sys != 0) {
            DialogBoxClosedMessage msg;
            Messages::Send(&msg, sys);
        }
    }
    return true;
}
