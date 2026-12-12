#pragma once
#include "NoWinClassMacros.h"
// sizeof 0x150
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include "Resources.h"

namespace GUI
{
class GUIAchievementUnlocked : public GUI::GUIScene
{
  public:
    // s_classInfo 0x00C06678, linked to GUIScene's under the guard 0x00C35E38 by
    // GetClassInfo 0x00707A20 and RegisterClass 0x00707A50
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x00707A20
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x00707C20
    virtual void RegisterClass()             // override slot 2, 0x00707A50
    {
        if (StaticClassInfo()->id == -1)
        {
            if (GUIScene::StaticClassInfo()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    // Both special members are implicit. Only the constructors (0x007075E0 and
    // 0x00707A90) install the four derived vftables. The destructor at
    // 0x00707B80 leaves them untouched, unlike an empty user-defined one.
    virtual void Close(); // override slot 6, 0x00707460
    GUIAchievementUnlocked(const ECBase::ECString &title, const ECBase::ECString &text, const ECBase::ECString &icon,
                           float displayTime); // 0x007075E0
    bool IsIconLoaded();                       // 0x00707480
    void SetAchievement(const ECBase::ECString &name, const ECBase::ECString &text, const ECBase::ECString &icon,
                        float displayTime); // 0x007074A0

    SmartData::Attribute<ECBase::ECString> title; // +0xC0
    SmartData::Attribute<ECBase::ECString> text;  // +0xE8
    SmartData::Attribute<ECBase::ECString> icon;  // +0x110
    SmartData::Attribute<float> displayTime;      // +0x138
    Resources iconRes;                            // +0x148
    bool loaded;                                  // +0x14C
};
} // namespace GUI
