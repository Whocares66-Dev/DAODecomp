// Candidate for 0x005129E0 GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDblClickMessage. Check: python tools/daocheck.py <this file>

#include "GUI/ScaleformManager.h"

// FUNCTION: 0x005129E0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDblClickMessage(const ::GUICursorMiddleButtonDblClickMessage& message) {
    DispatchMouseDown(2, true);
    return true;
}