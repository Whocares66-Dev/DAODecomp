#include "GUI/GUIWorldMap.h"
#include "CClientExoApp.h"
#include "GUI/GUIBookback.h"
#include "GUI/ScaleformManager.h"
#include "GuiMovie.h"
#include "IGUISystem.h"
#include "gfx/GFxPlayer.h"

extern GUI::ScaleformManager *g_scaleformManager;

#pragma warning(disable : 4716) // RegisterClass inherits an int return type,
                                // but the original returns no value.

namespace GUI
{

Messages::ClassInfo GUIWorldMap::s_classInfo = {-1, 0};

static __forceinline Messages::ClassInfo *SceneClassInfo()
{
    return static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)();
}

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
    char travelling = 0;
    volatile char fallback = 0;
    GuiMovie *movie = g_scaleformManager->FindMovie(L"WorldMap");
    if (movie != 0)
    {
        GFxValue result;
        if (movie->Invoke("WorldMap.GetTravelling", &result, 0, 0))
        {
            travelling = result.GetBool();
        }
        bool ok = movie->Invoke("WorldMap.GetAnimating", &result, 0, 0);
        char animating = ok ? result.GetBool() : fallback;
        if (travelling != 0)
        {
            if (animating == 0)
            {
                movie->Invoke("WorldMap.AreaLoadedNotify", &result, 0, 0);
            }
            return false;
        }
    }
    return true;
}

// FUNCTION: 0x0072EEF0
Messages::ClassInfo *GUIWorldMap::GetClassInfo()
{
    return StaticClassInfo();
}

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
int GUIWorldMap::RegisterClass()
{
    if (StaticClassInfo()->id == -1 && SceneClassInfo()->id == -1)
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
