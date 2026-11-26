// Candidate for 0x007281B0 GUI::GUIFadeToBlackLoading::HandleMessage_FadeCompleteMessage. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIFadeToBlackLoading {
public:
    int pad0[0x30];      // 0x00..0xBF
    bool unkC0;          // 0xC0
    bool HandleMessage_FadeCompleteMessage(int message);
};
}

// FUNCTION: 0x007281B0
bool GUI::GUIFadeToBlackLoading::HandleMessage_FadeCompleteMessage(int message)
{
    return unkC0 = true;
}
