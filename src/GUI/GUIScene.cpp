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

Messages::ClassInfo GUI::GUIScene::s_classInfo = {-1, 0};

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

template <> __declspec(noalias) SmartData::Attribute<bool>::Attribute(const bool &) throw();
// FUNCTION: 0x00A55AC0
GUI::GUIScene::GUIScene(const ECBase::ECString &name, const ECBase::ECString &file, int layer, unsigned int behaviour,
                        unsigned int flags)
    : name(name), filename(file), layer(layer), behaviourMask(behaviour), movieFlags(flags), cached(false)
{
    system = 0;
    shown = false;
    hiddenKept = false;
    field_0xBE = 0;
    field_0xBF = 0;
    AddNamedMember(L"Filename", &filename);
    AddNamedMember(L"Cached", &cached);
    Observe(static_cast<Messages::Observable *>(&cached));
}
