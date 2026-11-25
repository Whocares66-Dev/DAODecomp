#include "GUI/DialogBoxClosedMessage.h"  // verified class header (tools/adopt.py)
namespace Messages {

bool Send(void* param_1, void* param_2);
}

namespace GUI {

}

#include "CClientExoApp.h"



namespace GUI {
class GUILogin {
public:
    bool HandleMessage_ErrorResultMessage(void* message);
};
}

// FUNCTION: 0x0061B0E0
bool GUI::GUILogin::HandleMessage_ErrorResultMessage(void* message) {
    if (g_clientExoApp != 0) {
        void* sys = g_clientExoApp->guiSystem;
        if (sys != 0) {
            DialogBoxClosedMessage msg;
            Messages::Send(&msg, sys);
        }
    }
    return true;
}
