#include "GUI/GUIScene.h"
#include "GUI/GUISystem.h"
#include "GUI/GUIManager.h"
#include "IGUISystem.h"
#include "CClientExoApp.h"
#include "Eclipse/IGraphicsInternal.h"
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "Messages/Observer.h"
#include "ECBase/ECString.h"

extern Eclipse::IGraphicsInternal *g_graphics;

// The class info itself: the scenes' own class infos call it with no this set
// up.
// FUNCTION: 0x00619AF0
Messages::ClassInfo *GUI::GUIScene::GetClassInfo(...)
{
    return StaticClassInfo();
}

// FUNCTION: 0x0061C9D0
GUI::GUIScene::GUIScene(const GUIScene &other)
    : SmartData::SmartObject(other), name(other.name), filename(other.filename), layer(other.layer),
      behaviourMask(other.behaviourMask), movieFlags(other.movieFlags), cached(other.cached), system(other.system),
      shown(other.shown), hiddenKept(other.hiddenKept), field_0xBE(other.field_0xBE), field_0xBF(other.field_0xBF)
{
}

// FUNCTION: 0x0061CAE0
Messages::ClassInfo *GUI::GUIScene::GetClassInfo()
{
    return static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)();
}

// FUNCTION: 0x0061CAF0
SmartData::SmartObject *GUI::GUIScene::Clone()
{
    return new GUIScene(*this);
}

// FUNCTION: 0x00A55820
void GUI::GUIScene::OnShow()
{
    if (!name.empty())
    {
        if ((behaviourMask & 1) != 0)
        {
            g_graphics->SetWorldVisible(false);
        }
        system->OpenScreen(name);
        if ((behaviourMask & 2) != 0)
        {
            GUIManager::Get()->PlayGUISound(2, L"Click");
        }
        shown = true;
        hiddenKept = false;
        if ((behaviourMask & 8) != 0)
        {
            g_clientExoApp->guiSystem->SetShowBookBack(true);
            g_clientExoApp->guiSystem->ShowScene(0x3b);
        }
    }
}

// FUNCTION: 0x00A55910
void GUI::GUIScene::Close()
{
    if (!name.empty())
    {
        if ((behaviourMask & 1) != 0)
        {
            g_graphics->SetWorldVisible(true);
        }
        if ((behaviourMask & 4) != 0)
        {
            system->PlayOutroByName(name);
        }
        else
        {
            system->CloseScreen(name);
        }
        shown = false;
        hiddenKept = false;
        if ((behaviourMask & 8) != 0)
        {
            g_clientExoApp->guiSystem->SetShowBookBack(false);
        }
    }
}

// FUNCTION: 0x00A55990
void GUI::GUIScene::Hide()
{
    if (!name.empty())
    {
        if ((behaviourMask & 1) != 0)
        {
            g_graphics->SetWorldVisible(true);
        }
        system->HideScreen(name);
        shown = false;
        hiddenKept = true;
    }
}

// FUNCTION: 0x00A559E0
GUI::GUIScene::~GUIScene()
{
}

// FUNCTION: 0x00A55A70
void GUI::GUIScene::OnNotify(void *message)
{
    if (message == &cached)
    {
        int id = system->SceneIdByName(name);
        if (cached.Get())
        {
            system->CacheScene(id);
            return;
        }
        system->UncacheScene(id);
    }
}
