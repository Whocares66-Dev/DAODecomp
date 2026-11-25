#include "GUI/DragonAgeGUISystem.h"

// FUNCTION: 0x00610660
GUI::DragonAgeGUISystem::DragonAgeGUISystem(const DragonAgeGUISystem& other)
    : GUISystem(), attr138(0), attr148(false), selectedChar(0u), attr16c(ECBase::ECString()),
      attr194(false), attr1a4(0), attr1b4(ECBase::ECDynArray<HighlightInfo*>(0)),
      fullScreenRing(0u), fullScreens(0u),
      str1fc(), str218(), attr238(false), attr248(0u), attr258(0), attr268(false)
{
}
