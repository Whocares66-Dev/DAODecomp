// Candidate for 0x00512970 GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage. Check: python tools/daocheck.py <this file>

#include "GUI/ScaleformManager.h"

// FUNCTION: 0x00512970
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage(const ::GUICursorLeftButtonUpMessage& message) {
    DispatchMouseUp(0);
    return true;
}