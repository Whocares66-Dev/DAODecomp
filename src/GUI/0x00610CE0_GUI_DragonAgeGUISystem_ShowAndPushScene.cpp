#include "GUI/DragonAgeGUISystem.h"
#include "ECBase/ECDynArray.h"
// The exe calls push_back out of line.
template<> void std::vector<unsigned int>::push_back(const unsigned int& value);



// FUNCTION: 0x00610CE0
void GUI::DragonAgeGUISystem::ShowAndPushScene(unsigned int sceneId)
{
    if (fullScreenRing.VectorContains(sceneId))
        lastRingFullScreen = sceneId;
    ShowScene(sceneId);
    fullScreens.push_back(sceneId);
}
