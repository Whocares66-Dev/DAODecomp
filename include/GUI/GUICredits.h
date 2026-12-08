#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUICredits: verify and fix; every
// line is from what matched files prove. sizeof 0x114 (structs.csv / matched
// files), 0 virtual slots own, 6 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include <string>
#include <stddef.h>
class GUICredits;
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUICredits : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x0071F790
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x0071F8F0
    virtual void RegisterClass()             // override slot 2, 0x0071F7C0
    {
        if (StaticClassInfo()->id == -1)
        {
            if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUICredits(); // override slot 4, 0x0071F960
    virtual void OnShow(); // override slot 5, 0x0071FBC0
    virtual void Close();  // override slot 6, 0x0071F620
    // virtual ~GUICredits();  // override slot 2 of the table at +8, 0x0071F760
    // (not declared: secondary table) virtual ~GUICredits();  // override slot 1
    // of the table at +28, 0x0071F770 (not declared: secondary table) virtual
    // ~GUICredits();  // override slot 0 of the table at +32, 0x0071F780 (not
    // declared: secondary table)
    unsigned CountNewlines(const ECBase::ECString *text); // 0x0071F8B0
    GUICredits(const GUICredits &other);        // 0x0071F800
    GUICredits();                               // 0x0071F980

    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attrString; // +0xC0
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        data0e8;              // +0xE8
    ECBase::ECString credits; // +0xF8 (assigned with ECString::operator= 0x004C2AB0 in 0x005DD310)
};
} // namespace GUI
typedef char GUI__GUICredits_off_attrString[offsetof(GUI::GUICredits, attrString) == 0xC0 ? 1 : -1];
typedef char GUI__GUICredits_off_data0e8[offsetof(GUI::GUICredits, data0e8) == 0xE8 ? 1 : -1];
typedef char GUI__GUICredits_off_credits[offsetof(GUI::GUICredits, credits) == 0xF8 ? 1 : -1];
typedef char GUI__GUICredits_size[sizeof(GUI::GUICredits) == 0x114 ? 1 : -1];
