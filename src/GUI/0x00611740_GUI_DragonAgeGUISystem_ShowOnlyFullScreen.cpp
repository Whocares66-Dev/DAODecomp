#include "GUI/DragonAgeGUISystem.h"
// The exe calls empty out of line (0x0086BEE0, one folded body for 4-byte elements).
template<> bool std::vector<unsigned int>::empty() const;

// FUNCTION: 0x00611740
void GUI::DragonAgeGUISystem::ShowOnlyFullScreen(unsigned int sceneId)
{
    while (!fullScreens.empty()) {
        PopFullScreen();
    }
    ShowAndPushScene(sceneId);
}
