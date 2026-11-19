// Candidate for 0x005129D0 GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformManager {
public:
    void DispatchMouseUp(int button);
    bool HandleMessage_GUICursorMiddleButtonUpMessage(void* message);
};
}

// FUNCTION: 0x005129D0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonUpMessage(void* message) {
    DispatchMouseUp(2);
    return true;
}
