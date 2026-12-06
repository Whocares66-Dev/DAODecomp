#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUICharacterRecord: verify and fix;
// every line is from what matched files prove. sizeof 0xD4 (structs.csv /
// matched files), 0 virtual slots own, 6 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "GUI/GUIScene.h"
#include <stddef.h>
namespace GUI
{
class GUIPaperdoll;
}
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUICharacterRecord : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x0073C110
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x0073C3B0
    virtual void RegisterClass()             // override slot 2, 0x0073C140
    {
        if (StaticClassInfo()->id == -1)
        {
            if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUICharacterRecord(); // override slot 4, 0x0073C420
    virtual void OnShow();         // override slot 5, 0x0073C1D0
    virtual void Close();          // override slot 6, 0x0073BF30
    // virtual ~GUICharacterRecord();  // override slot 2 of the table at +8,
    // 0x0073C0E0 (not declared: secondary table) virtual ~GUICharacterRecord();
    // // override slot 1 of the table at +28, 0x0073C0F0 (not declared: secondary
    // table) virtual ~GUICharacterRecord();  // override slot 0 of the table at
    // +32, 0x0073C100 (not declared: secondary table)
    void ForScript_SetGameCompletionPercentage(float param_1); // 0x0073BF80
    GUICharacterRecord(const GUICharacterRecord &other);       // 0x0073C180
    GUICharacterRecord();                                      // 0x0073C440
    void UpdatePaperdoll(float dt);                            // 0x0073BF60

    GUIPaperdoll *paperdoll; // +0xC0
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr; // +0xC4
};
} // namespace GUI
typedef char GUI__GUICharacterRecord_off_paperdoll[offsetof(GUI::GUICharacterRecord, paperdoll) == 0xC0 ? 1 : -1];
typedef char GUI__GUICharacterRecord_off_attr[offsetof(GUI::GUICharacterRecord, attr) == 0xC4 ? 1 : -1];
typedef char GUI__GUICharacterRecord_size[sizeof(GUI::GUICharacterRecord) == 0xD4 ? 1 : -1];
