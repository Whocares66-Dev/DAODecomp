// Candidate for 0x005129B0 GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDblClickMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class ScaleformManager {
public:
    void DispatchMouseDown(int button, bool dblclick);
    bool HandleMessage_GUICursorRightButtonDblClickMessage(int message);
};
}

// FUNCTION: 0x005129B0
bool GUI::ScaleformManager::HandleMessage_GUICursorRightButtonDblClickMessage(int message)
{
    DispatchMouseDown(1, true);
    return true;
}
