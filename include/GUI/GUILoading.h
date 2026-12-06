#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUILoading: verify and fix; every
// line is from what matched files prove.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "GUI/GUIScene.h"
#include "TlkString.h"
#include <stddef.h>
class GUILoading;
class LocString;
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUILoading : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x00728620
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x00728850
    virtual void RegisterClass()             // override slot 2, 0x00728650
    {
        if (StaticClassInfo()->id == -1)
        {
            if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUILoading(); // override slot 4, 0x007288C0
    virtual void OnShow(); // override slot 5, 0x0072B2A0
    virtual void Close();  // override slot 6, 0x0072E250
    // virtual ~GUILoading();  // override slot 2 of the table at +8, 0x00728610
    // (not declared: secondary table) virtual ~GUILoading();  // override slot 1
    // of the table at +28, 0x007285F0 (not declared: secondary table) virtual
    // ~GUILoading();  // override slot 0 of the table at +32, 0x00728600 (not
    // declared: secondary table)
    void ForScript_SetLoadHint(LocString *hint); // 0x00652730: SETLOADHINT 0x00660EE0 passes a LocString
                                                 // (LocString::LocString(unsigned) 0x004D1C70) on scene
                                                 // 0xE (ShowLoading 0x00610840)
    GUILoading(const GUILoading &other);         // 0x00728690
    GUILoading();                                // 0x007289F0

    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        GUILoading_data; // +0xC0
};
} // namespace GUI
typedef char GUI__GUILoading_off_GUILoading_data[offsetof(GUI::GUILoading, GUILoading_data) == 0xC0 ? 1 : -1];
typedef char GUI__GUILoading_size[sizeof(GUI::GUILoading) == 0xF4 ? 1 : -1];
