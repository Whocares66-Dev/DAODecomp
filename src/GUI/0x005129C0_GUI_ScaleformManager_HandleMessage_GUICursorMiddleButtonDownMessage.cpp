// Candidate for 0x005129C0 GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformManager {
public:
    void DispatchMouseDown(int button, bool dblclick);
    bool HandleMessage_GUICursorMiddleButtonDownMessage(int message);
};
}

// FUNCTION: 0x005129C0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDownMessage(int message) {
    DispatchMouseDown(2, false);
    return true;
}
