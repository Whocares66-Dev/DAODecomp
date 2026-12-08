#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUIMain: verify and fix; every line
// is from what matched files prove.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUIMain : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_GUARDED(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x00733200
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x00733270
    virtual void RegisterClass()             // override slot 2, 0x00733230
    {
        if (StaticClassInfo()->id == -1)
        {
            if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUIMain();    // 0x00733150 (slot 4 deleting destructor: 0x00733300)
    virtual void OnShow(); // override slot 5, 0x0072B2A0
    virtual void Close();  // override slot 6, 0x0072DB00
    // virtual ~GUIMain();  // override slot 2 of the table at +8, 0x007331D0 (not
    // declared: secondary table) virtual ~GUIMain();  // override slot 1 of the
    // table at +28, 0x007331E0 (not declared: secondary table) virtual
    // ~GUIMain();  // override slot 0 of the table at +32, 0x007331F0 (not
    // declared: secondary table)
    GUIMain(); // 0x00733320

    static const float s_defaultMinimapDistance;

    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        GUIMain_data; // +0xC0
};
} // namespace GUI
