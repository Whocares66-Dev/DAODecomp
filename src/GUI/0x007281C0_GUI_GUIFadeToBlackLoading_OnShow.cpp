// Candidate for 0x007281C0 GUI::GUIFadeToBlackLoading::OnShow. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUIScene {
public:
    int pad0[0x30];      // 0x00..0xBF
    void OnShow();
};
}

namespace GUI {
class GUIFadeToBlackLoading : public GUI::GUIScene {
public:
    bool unkC0;          // 0xC0
    void OnShow();
};
}

// FUNCTION: 0x007281C0
void GUI::GUIFadeToBlackLoading::OnShow()
{
    unkC0 = false;
    GUIScene::OnShow();
}
