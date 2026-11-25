// Candidate for 0x007281C0 GUI::GUIFadeToBlackLoading::OnShow. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "GUI/GUIScene.h"
namespace GUI {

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
