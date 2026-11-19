// Candidate for 0x00512960 GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDownMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformManager {
public:
    void DispatchMouseDown(int button, bool dblclick);
    bool HandleMessage_GUICursorLeftButtonDownMessage(int message);
};
}

// FUNCTION: 0x00512960
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDownMessage(int message) {
    DispatchMouseDown(0, false);
    return true;
}
