#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUIAchievementUnlocked: verify and
// fix; every line is from what matched files prove. sizeof 0x150 (structs.csv /
// matched files), 0 virtual slots own, 5 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include "Resources.h"
#include <stddef.h>
#ifdef GetClassInfo
#undef GetClassInfo // windows.h macros: they would rename the
                    // GetClassInfo/RegisterClass overrides (to ...A) and add
                    // two slots
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif
class AttrStr;
class GUIAchievementUnlocked;
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUIAchievementUnlocked : public GUI::GUIScene
{
  public:
    // s_classInfo 0x00C06678, linked to GUIScene's under the guard 0x00C35E38 by
    // GetClassInfo 0x00707A20 and RegisterClass 0x00707A50
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x00707A20
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x00707C20
    virtual void RegisterClass()             // override slot 2, 0x00707A50
    {
        if (StaticClassInfo()->id == -1)
        {
            if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    // No user-declared destructor: the original's is implicit. Its body at
    // 0x00707B80 stores none of GUIAchievementUnlocked's vftables (vftable
    // 0x00B15A60, _at_8 0x00B15A50, _at_1c 0x00B159F4, _at_20 0x00B159E0; stored
    // only by the constructors 0x007075E0, 0x00707A90), as only VC8's
    // compiler-generated destructor compiles; a user-declared one, even empty,
    // re-stores all four. (implicit) virtual ~GUIAchievementUnlocked();  //
    // override slot 4, scalar deleting destructor 0x00707C90
    virtual void Close(); // override slot 6, 0x00707460
    // virtual ~GUIAchievementUnlocked();  // override slot 2 of the table at +8,
    // 0x007079F0 (not declared: secondary table) virtual
    // ~GUIAchievementUnlocked();  // override slot 1 of the table at +28,
    // 0x00707A00 (not declared: secondary table) virtual
    // ~GUIAchievementUnlocked();  // override slot 0 of the table at +32,
    // 0x00707A10 (not declared: secondary table)
    GUIAchievementUnlocked(const ECBase::ECString &title, const ECBase::ECString &text, const ECBase::ECString &icon,
                           float displayTime);                   // 0x007075E0
    GUIAchievementUnlocked(const GUIAchievementUnlocked &other); // 0x00707A90
    bool IsIconLoaded();                                         // 0x00707480
    // name and description go to Attribute<ECString>::Set (slot 21) of
    // attr0C0/attr0E8, icon through ToLowerAscii 0x004C3970
    void SetAchievement(const ECBase::ECString &name, const ECBase::ECString &description, const ECBase::ECString &icon,
                        float d); // 0x007074A0

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr0C0; // +0xC0
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr0E8; // +0xE8
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr110; // +0x110
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr138;        // +0x138
    Resources iconRes;  // +0x148
    bool loaded;        // +0x14C
    char pad_014D[0x3]; // +0x14D to the end, nothing proves a field
};
} // namespace GUI
typedef char GUI__GUIAchievementUnlocked_off_attr0C0[offsetof(GUI::GUIAchievementUnlocked, attr0C0) == 0xC0 ? 1 : -1];
typedef char GUI__GUIAchievementUnlocked_off_attr0E8[offsetof(GUI::GUIAchievementUnlocked, attr0E8) == 0xE8 ? 1 : -1];
typedef char GUI__GUIAchievementUnlocked_off_attr110[offsetof(GUI::GUIAchievementUnlocked, attr110) == 0x110 ? 1 : -1];
typedef char GUI__GUIAchievementUnlocked_off_attr138[offsetof(GUI::GUIAchievementUnlocked, attr138) == 0x138 ? 1 : -1];
typedef char GUI__GUIAchievementUnlocked_off_iconRes[offsetof(GUI::GUIAchievementUnlocked, iconRes) == 0x148 ? 1 : -1];
typedef char GUI__GUIAchievementUnlocked_off_loaded[offsetof(GUI::GUIAchievementUnlocked, loaded) == 0x14C ? 1 : -1];
typedef char GUI__GUIAchievementUnlocked_size[sizeof(GUI::GUIAchievementUnlocked) == 0x150 ? 1 : -1];
