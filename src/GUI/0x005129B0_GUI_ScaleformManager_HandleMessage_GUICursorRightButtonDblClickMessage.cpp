// Candidate for 0x005129B0 GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDblClickMessage. Check: python tools/daocheck.py <this file>

#include "GUI/ScaleformManager.h"

// FUNCTION: 0x005129B0
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDblClickMessage(const ::GUICursorRightButtonDblClickMessage& message) {
    DispatchMouseDown(1, true);
    return true;
}