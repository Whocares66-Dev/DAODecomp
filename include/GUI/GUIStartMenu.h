#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUIStartMenu: verify and fix; every
// line is from what matched files prove.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUIStartMenu : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x0072E790
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x0072E880
    virtual void RegisterClass()             // override slot 2, 0x0072E7C0
    {
        if (StaticClassInfo()->id == -1)
        {
            if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUIStartMenu(); // 0x0072E6E0 (slot 4 deleting destructor:
                             // 0x0072E8F0)
    virtual void Close();    // override slot 6, 0x0072E6C0
    // virtual ~GUIStartMenu();  // override slot 2 of the table at +8, 0x0072E780
    // (not declared: secondary table) virtual ~GUIStartMenu();  // override slot
    // 1 of the table at +28, 0x0072E760 (not declared: secondary table) virtual
    // ~GUIStartMenu();  // override slot 0 of the table at +32, 0x0072E770 (not
    // declared: secondary table)
    GUIStartMenu(const GUIStartMenu &other); // 0x0072E800
    GUIStartMenu();                          // 0x0072E910

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        data; // +0xC0
};
} // namespace GUI
typedef char GUI__GUIStartMenu_off_data[offsetof(GUI::GUIStartMenu, data) == 0xC0 ? 1 : -1];
typedef char GUI__GUIStartMenu_size[sizeof(GUI::GUIStartMenu) == 0xE8 ? 1 : -1];
