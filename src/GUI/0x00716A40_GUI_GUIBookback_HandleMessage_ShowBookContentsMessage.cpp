// Candidate for 0x00716A40 GUI::GUIBookback::HandleMessage_ShowBookContentsMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIBookback {
public:
    void SetShowContents(bool show);
    bool HandleMessage_ShowBookContentsMessage(void* message);
};
}

// FUNCTION: 0x00716A40
bool GUI::GUIBookback::HandleMessage_ShowBookContentsMessage(void* message)
{
    SetShowContents(true);
    return true;
}
