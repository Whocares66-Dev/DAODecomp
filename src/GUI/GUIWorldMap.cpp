#include "PCH/GUIPCH.h"
#include "GUI/GUIWorldMap.h"
#include "GUI/GUIBookback.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "gfx/GFxPlayer.h"
#include "CClientExoApp.h"
#include "IGUISystem.h"

extern GUI::ScaleformManager *g_scaleformManager;

namespace GUI
{
Messages::ClassInfo GUIWorldMap::s_classInfo = {-1, 0};

// FUNCTION: 0x0072ECE0
GUIWorldMap::GUIWorldMap() : GUIScene(L"WorldMap", L"WorldMap", 3, 8, 0x10)
{
}

// FUNCTION: 0x0072EDA0
GUIWorldMap::~GUIWorldMap()
{
}

// FUNCTION: 0x0072EDC0
bool GUIWorldMap::PollTravelDone()
{
    bool travelling = false;
    bool animating = false;
    GuiMovie *movie = g_scaleformManager->FindMovie(L"WorldMap");
    if (movie != 0)
    {
        GFxValue result;
        if (movie->Invoke("WorldMap.GetTravelling", &result, 0, 0))
            travelling = result.GetBool();
        if (movie->Invoke("WorldMap.GetAnimating", &result, 0, 0))
            animating = result.GetBool();
        if (travelling)
        {
            if (!animating)
            {
                movie->Invoke("WorldMap.AreaLoadedNotify", &result, 0, 0);
            }
            return false;
        }
    }
    return true;
}

// FUNCTION: 0x0072EEC0 [thunk]:GUI::GUIWorldMap::`vector deleting destructor'

// FUNCTION: 0x0072EED0 [thunk]:GUI::GUIWorldMap::`vector deleting destructor'

// FUNCTION: 0x0072EEE0 [thunk]:GUI::GUIWorldMap::`vector deleting destructor'

// FUNCTION: 0x0072EEF0
Messages::ClassInfo *GUIWorldMap::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072EF20 GUI::GUIWorldMap::`scalar deleting destructor'

// FUNCTION: 0x0072EF40
void GUIWorldMap::Close()
{
    GUIScene::Close();
    GUIBookback *bookback = static_cast<GUIBookback *>(g_clientExoApp->GetGUISystem()->Scene(0x3b));
    if (bookback != 0)
    {
        bookback->SetShowBlack(false);
    }
}

// FUNCTION: 0x0072EF70
void GUIWorldMap::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && GUIScene::StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x0072EFB0
SmartData::SmartObject *GUIWorldMap::Clone()
{
    return new GUIWorldMap(*this);
}

} // namespace GUI
