// Candidate for 0x005129C0 GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage. Check: python tools/daocheck.py <this file>

#include "GUI/ScaleformManager.h"

// FUNCTION: 0x005129C0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage(const ::GUICursorMiddleButtonDownMessage& message) {
    DispatchMouseDown(2, false);
    return true;
}