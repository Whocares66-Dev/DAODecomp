// Candidate for 0x00512990 GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformManager {
public:
    void DispatchMouseDown(int button, bool dblclick);
    bool HandleMessage_GUICursorRightButtonDownMessage(int message);
};
}

// FUNCTION: 0x00512990
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDownMessage(int message) {
    DispatchMouseDown(1, false);
    return true;
}
