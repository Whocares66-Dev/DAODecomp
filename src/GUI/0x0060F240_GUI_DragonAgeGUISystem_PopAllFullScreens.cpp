#include "GUI/DragonAgeGUISystem.h"
// The exe calls empty() out of line (0x0086BEE0, one folded COMDAT for vectors of 4-byte elements).
template<> bool std::vector<unsigned int>::empty() const;

// FUNCTION: 0x0060F240
void GUI::DragonAgeGUISystem::PopAllFullScreens()
{
    if (!fullScreens.empty()) {
        do {
            PopFullScreen();
        } while (!fullScreens.empty());
    }
}
