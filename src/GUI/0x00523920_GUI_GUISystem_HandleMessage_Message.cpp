#include "GUI/GUISystem.h"
#include "GUI/ScaleformManager.h"
#include "Messages/Message.h"

namespace Messages {
    bool Send(const Messages::Message& message, GUI::ScaleformManager* target);
}

// FUNCTION: 0x00523920
bool GUI::GUISystem::HandleMessage_Message(const Messages::Message& message)
{
    bool result = false;
    ScaleformManager* m = scaleformManager;
    if (m != 0) {
        result = Messages::Send(message, m);
    }
    return result;
}
