// Candidate for 0x00512960 GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDownMessage. Check: python tools/daocheck.py <this file>

#include "GUI/ScaleformManager.h"

// FUNCTION: 0x00512960
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDownMessage(const ::GUICursorLeftButtonDownMessage& message) {
    DispatchMouseDown(0, false);
    return true;
}