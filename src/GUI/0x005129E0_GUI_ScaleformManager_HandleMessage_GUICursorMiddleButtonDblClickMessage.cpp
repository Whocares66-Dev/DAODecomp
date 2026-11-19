// Candidate for 0x005129E0 GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDblClickMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformManager {
public:
    void DispatchMouseDown(int button, bool dblclick);
    bool HandleMessage_GUICursorMiddleButtonDblClickMessage(int message);
};
}

// FUNCTION: 0x005129E0
bool GUI::ScaleformManager::HandleMessage_GUICursorMiddleButtonDblClickMessage(int message) {
    DispatchMouseDown(2, true);
    return true;
}
