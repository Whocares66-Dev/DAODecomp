#include "GUI/GUISystem.h"
#include "GUI/SetCursorMessage.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x00523940
bool GUI::GUISystem::HandleMessage_SetCursorMessage(const ::GUI::SetCursorMessage& message)
{
    SetCursor(const_cast<ECBase::ECString*>(&message.text));
    return true;
}
