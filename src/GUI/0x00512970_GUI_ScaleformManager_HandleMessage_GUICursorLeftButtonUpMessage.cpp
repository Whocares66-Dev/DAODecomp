// Candidate for 0x00512970 GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformManager {
public:
    void DispatchMouseUp(int button);
    bool HandleMessage_GUICursorLeftButtonUpMessage(int message);
};
}

// FUNCTION: 0x00512970
bool GUI::ScaleformManager::HandleMessage_GUICursorLeftButtonUpMessage(int message) {
    DispatchMouseUp(0);
    return true;
}
