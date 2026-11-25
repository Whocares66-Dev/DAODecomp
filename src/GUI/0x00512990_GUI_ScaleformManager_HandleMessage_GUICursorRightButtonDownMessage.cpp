// Candidate for 0x00512990 GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage. Check: python tools/daocheck.py <this file>

#include "GUI/ScaleformManager.h"

// FUNCTION: 0x00512990
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage(const ::GUICursorRightButtonDownMessage& message) {
    DispatchMouseDown(1, false);
    return true;
}