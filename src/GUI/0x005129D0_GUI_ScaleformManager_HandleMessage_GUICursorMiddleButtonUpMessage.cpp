// Candidate for 0x005129D0 GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage. Check: python tools/daocheck.py <this file>

#include "GUI/ScaleformManager.h"

// FUNCTION: 0x005129D0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage(const ::GUICursorMiddleButtonUpMessage& message) {
    DispatchMouseUp(2);
    return true;
}