#include "GUI/GUIAchievementUnlocked.h"
#include "SmartData/IAttribute.h"
#include "ECBase/ECString.h"
#include "Resources.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "GUI/GUIScene.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUIAchievementUnlocked::s_classInfo = {-1, 0};

#pragma warning(disable : 4716)

#undef GetClassInfo

#undef RegisterClass

extern const unsigned int DAT_00AF0468;

namespace Stand
{
class Prim
{
  public:
    virtual void *GetClassInfo();
    virtual void *Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~Prim();
    int pad[(0x8 - 4) / 4];
};
} // namespace Stand

namespace Stand
{
class Sec8
{
  public:
    virtual void OnNotify(void *m);
    int pad[(0x14 - 4) / 4];
};
} // namespace Stand

namespace Stand
{
class Sec1C
{
  public:
    virtual void OnNotifierDestroyed(void *a);
};
} // namespace Stand

namespace Stand
{
class Sec20
{
  public:
    virtual ~Sec20();
    int pad[(0xA0 - 4) / 4];
};
} // namespace Stand

// From src/GUI/0x00707460_GUI_GUIAchievementUnlocked_Close.cpp
// FUNCTION: 0x00707460
void GUI::GUIAchievementUnlocked::Close()
{
    GUI::GUIScene::Close();
    iconRes.Release();
    loaded = false;
}

// From src/GUI/0x00707480_GUI_GUIAchievementUnlocked_IsIconLoaded.cpp
// FUNCTION: 0x00707480
bool GUI::GUIAchievementUnlocked::IsIconLoaded()
{
    return iconRes.State() == 2;
}

// From src/GUI/0x007074A0_GUI_GUIAchievementUnlocked_SetAchievement.cpp
// FUNCTION: 0x007074A0
void GUI::GUIAchievementUnlocked::SetAchievement(const ECBase::ECString &name, const ECBase::ECString &description,
                                                 const ECBase::ECString &icon, float d)
{
    if (!loaded)
    {
        loaded = true;
        attr0C0.Set(name);
        attr0E8.Set(description);
        attr110.Set(icon.ToLowerAscii() + L".dds");
        attr138.Set(d);
        iconRes = Resources::FindNoWait(*(attr110.GetValueAddress()), DAT_00AF0468);
    }
}

// FUNCTION: 0x007075E0
GUI::GUIAchievementUnlocked::GUIAchievementUnlocked(const ECBase::ECString &title, const ECBase::ECString &text,
                                                    const ECBase::ECString &icon, float displayTime)
    : GUIScene(L"GUIAchievementUnlocked", L"GUIAchievementUnlocked", 7, 2, 0), attr0C0(), attr0E8(), attr110(),
      attr138(0.0f)
{
    loaded = false;
    SmartData::TokenManager::Get()->RegisterToken(L"GUIAchievementUnlocked", this);
    attr0C0.Set(title);
    attr0E8.Set(text);
    attr110.Set(icon.ToLowerAscii() + L".dds");
    attr138.Set(displayTime);
    AddNamedMember(L"Title", &attr0C0);
    AddNamedMember(L"Text", &attr0E8);
    AddNamedMember(L"Icon", &attr110);
    AddNamedMember(L"DisplayTime", &attr138);
}

// From src/GUI/0x00707A20_GUI_GUIAchievementUnlocked_GetClassInfo.cpp
// FUNCTION: 0x00707A20
Messages::ClassInfo *GUI::GUIAchievementUnlocked::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x00707A50_GUI_GUIAchievementUnlocked_RegisterClass.cpp
// FUNCTION: 0x00707A50
int GUI::GUIAchievementUnlocked::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
} // HACK(0x00707A50): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// From src/GUI/0x00707A90_GUI_GUIAchievementUnlocked_GUIAchievementUnlocked.cpp
// FUNCTION: 0x00707A90
GUI::GUIAchievementUnlocked::GUIAchievementUnlocked(const GUIAchievementUnlocked &other)
    : GUIScene(other), attr0C0(other.attr0C0), attr0E8(other.attr0E8), attr110(other.attr110), attr138(other.attr138),
      iconRes(other.iconRes)
{
    loaded = other.loaded;
}

// From src/GUI/0x00707B80_GUI_GUIAchievementUnlocked_GUIAchievementUnlocked.cpp
// FUNCTION: 0x00707B80 GUI::GUIAchievementUnlocked::~GUIAchievementUnlocked
void EmitGUIAchievementUnlockedDestructor(GUI::GUIAchievementUnlocked *object)
{
    object->GUI::GUIAchievementUnlocked::~GUIAchievementUnlocked();
}

// From src/GUI/0x00707C20_GUI_GUIAchievementUnlocked_Clone.cpp
// FUNCTION: 0x00707C20
SmartData::SmartObject *GUI::GUIAchievementUnlocked::Clone()
{
    return new GUIAchievementUnlocked(*this);
}
