// Candidate for 0x00512980 GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDblClickMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformManager {
public:
    void DispatchMouseDown(int button, bool dblclick);
    bool HandleMessage_GUICursorLeftButtonDblClickMessage(int message);
};
}

// FUNCTION: 0x00512980
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonDblClickMessage(int message) {
    DispatchMouseDown(0, true);
    return true;
}
