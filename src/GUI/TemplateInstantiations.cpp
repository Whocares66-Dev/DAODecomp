#include "WStringMap.h"
#include "gfx/GFxPlayer.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIBookback.h"

// From src/GUI/0x00515CE0_GuiMovieDefCache_GuiMovieDefCache.cpp
// FUNCTION: 0x00515CE0
template <class T> WStringMap<T>::WStringMap(T defaultValue)
{
    this->defaultValue = defaultValue;
}

template WStringMap<GPtr<GFxMovieDef> >::WStringMap(GPtr<GFxMovieDef>);

// From src/GUI/0x0060F1E0_GUI_DragonAgeGUISystem_PopFullScreen.cpp
// FUNCTION: 0x0060F1E0
void GUI::DragonAgeGUISystem::PopFullScreen()
{
    if (fullScreens.size() != 0)
    {
        CloseScene(fullScreens.Back());
        fullScreens.pop_back();
    }
}

// From src/GUI/0x007169D0_GUI_GUIBookback_OnShow.cpp
// FUNCTION: 0x007169D0
void GUI::GUIBookback::OnShow()
{
    if (!shown)
    {
        GUIScene::OnShow();
        attr0C0.Set(false);
    }
}
