// Candidate for 0x005129A0 GUI::ScaleformManager::HandleMessage_GUICursorRightButtonUpMessage. Check: python tools/daocheck.py <this file>

#include "GUI/ScaleformManager.h"

// FUNCTION: 0x005129A0
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonUpMessage(const ::GUICursorRightButtonUpMessage& message) {
    DispatchMouseUp(1);
    return true;
}