#include "PCH/GUIPCH.h"
#include "GUI/GUIAchievementUnlocked.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUIAchievementUnlocked::s_classInfo = {-1, 0};

extern const unsigned int kReadPriorityMedium;

// FUNCTION: 0x00707460
void GUI::GUIAchievementUnlocked::Close()
{
    GUI::GUIScene::Close();
    iconRes.Release();
    loaded = false;
}

// FUNCTION: 0x00707480
bool GUI::GUIAchievementUnlocked::IsIconLoaded()
{
    return iconRes.State() == 2;
}

// FUNCTION: 0x007074A0
void GUI::GUIAchievementUnlocked::SetAchievement(const ECBase::ECString &name, const ECBase::ECString &text,
                                                 const ECBase::ECString &icon, float displayTime)
{
    if (!loaded)
    {
        loaded = true;
        this->title.Set(name);
        this->text.Set(text);
        this->icon.Set(icon.ToLowerAscii() + L".dds");
        this->displayTime.Set(displayTime);
        iconRes = Resources::FindNoWait(*this->icon.GetValueAddress(), kReadPriorityMedium);
    }
}

// FUNCTION: 0x007075E0
GUI::GUIAchievementUnlocked::GUIAchievementUnlocked(const ECBase::ECString &title, const ECBase::ECString &text,
                                                    const ECBase::ECString &icon, float displayTime)
    : GUIScene(L"GUIAchievementUnlocked", L"GUIAchievementUnlocked", 7, 2, 0), title(), text(), icon(),
      displayTime(0.0f)
{
    loaded = false;
    SmartData::TokenManager::Get()->RegisterToken(L"GUIAchievementUnlocked", this);
    this->title.Set(title);
    this->text.Set(text);
    this->icon.Set(icon.ToLowerAscii() + L".dds");
    this->displayTime.Set(displayTime);
    AddNamedMember(L"Title", &this->title);
    AddNamedMember(L"Text", &this->text);
    AddNamedMember(L"Icon", &this->icon);
    AddNamedMember(L"DisplayTime", &this->displayTime);
}

// FUNCTION: 0x007079F0 [thunk]:GUI::GUIAchievementUnlocked::`vector deleting destructor'
// FUNCTION: 0x00707A00 [thunk]:GUI::GUIAchievementUnlocked::`vector deleting destructor'
// FUNCTION: 0x00707A10 [thunk]:GUI::GUIAchievementUnlocked::`vector deleting destructor'

// FUNCTION: 0x00707A20 GUI::GUIAchievementUnlocked::GetClassInfo

// FUNCTION: 0x00707A50 GUI::GUIAchievementUnlocked::RegisterClass

// FUNCTION: 0x00707A90 GUI::GUIAchievementUnlocked::GUIAchievementUnlocked

// FUNCTION: 0x00707B80 GUI::GUIAchievementUnlocked::~GUIAchievementUnlocked

// FUNCTION: 0x00707C20
SmartData::SmartObject *GUI::GUIAchievementUnlocked::Clone()
{
    return new GUIAchievementUnlocked(*this);
}

// FUNCTION: 0x00707C90 GUI::GUIAchievementUnlocked::`scalar deleting destructor'
