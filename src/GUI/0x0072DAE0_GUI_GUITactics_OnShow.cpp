// Candidate for 0x0072DAE0 GUI::GUITactics::OnShow.

#include "GUI/GUIScene.h"
namespace GUI {

}

namespace GUI {
class GUITactics : public GUI::GUIScene {
public:
    unsigned int showCount;  // 0xC0
    void OnShow();
};
}

// FUNCTION: 0x0072DAE0
void GUI::GUITactics::OnShow()
{
    GUIScene::OnShow();
    showCount = showCount + 1;
}
