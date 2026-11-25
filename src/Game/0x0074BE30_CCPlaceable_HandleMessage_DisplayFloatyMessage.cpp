// Candidate for 0x0074BE30 CCPlaceable::HandleMessage_DisplayFloatyMessage.

#include "DisplayFloatyMessage.h"  // verified class header (tools/adopt.py)
namespace GUI {
class GUIFloatyLayer {
public:
    int AddMessageFloaty(void* object, void* text, int style, unsigned int colour, float duration);
};
}

namespace FloatyLayer {
GUI::GUIFloatyLayer* Get();
}



#include <CCPlaceable.h>

// FUNCTION: 0x0074BE30
bool CCPlaceable::HandleMessage_DisplayFloatyMessage(const ::DisplayFloatyMessage& msg_)
{
    DisplayFloatyMessage* msg = (DisplayFloatyMessage*)&msg_;
    FloatyLayer::Get()->AddMessageFloaty(this, (char*)msg + 8, 4, msg->colour, msg->duration);
    return true;
}
