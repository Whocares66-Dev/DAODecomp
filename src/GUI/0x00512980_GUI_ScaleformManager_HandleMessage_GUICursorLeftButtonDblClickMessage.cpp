// Candidate for 0x00512980 GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDblClickMessage. Check: python tools/daocheck.py <this file>

#include "GUI/ScaleformManager.h"

// FUNCTION: 0x00512980
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDblClickMessage(const ::GUICursorLeftButtonDblClickMessage& message) {
    DispatchMouseDown(0, true);
    return true;
}