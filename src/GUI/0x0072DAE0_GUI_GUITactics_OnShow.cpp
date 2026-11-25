// Candidate for 0x0072DAE0 GUI::GUITactics::OnShow.

#include "GUI/GUITactics.h"
#include "GUI/GUIScene.h"
namespace GUI {

}



// FUNCTION: 0x0072DAE0
void GUI::GUITactics::OnShow()
{
    GUIScene::OnShow();
    showCount = showCount + 1;
}
