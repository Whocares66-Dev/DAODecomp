// Candidate for 0x005129A0 GUI::ScaleformManager::HandleMessage_GUICursorRightButtonUpMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformManager {
public:
    void DispatchMouseUp(int button);
    bool HandleMessage_GUICursorRightButtonUpMessage(int message);
};
}

// FUNCTION: 0x005129A0
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonUpMessage(int message)
{
    DispatchMouseUp(1);
    return true;
}
