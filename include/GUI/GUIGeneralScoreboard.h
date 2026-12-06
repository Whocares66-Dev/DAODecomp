#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUIGeneralScoreboard: verify and
// fix; every line is from what matched files prove. sizeof 0xDC (structs.csv /
// matched files), 0 virtual slots own, 6 overrides.
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/ObserverNotification.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include <stddef.h>
#include "GUI/GeneralScoreboardEntry.h"
class GUIGeneralScoreboard;
namespace GUI
{
class GeneralScoreboardEntry;
}
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUIGeneralScoreboard : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x0072D640
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x0072D970
    virtual void RegisterClass()             // override slot 2, 0x0072D670
    {
        if (StaticClassInfo()->id == -1)
        {
            if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUIGeneralScoreboard(); // override slot 4, 0x0072D9E0
    virtual void OnShow();           // override slot 5, 0x0072B2A0
    virtual void Close();            // override slot 6, 0x0072D840
    // virtual ~GUIGeneralScoreboard();  // override slot 2 of the table at +8,
    // 0x0072D630 (not declared: secondary table) virtual ~GUIGeneralScoreboard();
    // // override slot 1 of the table at +28, 0x0072D610 (not declared: secondary
    // table) virtual ~GUIGeneralScoreboard();  // override slot 0 of the table at
    // +32, 0x0072D620 (not declared: secondary table)
    void ForScript_AddGeneralScoreboardEntry(const ECBase::ECString &name, int a, int b, int c, bool d,
                                             bool e);        // 0x0072D860
    GUIGeneralScoreboard();                                  // 0x0072D440
    GUIGeneralScoreboard(const GUIGeneralScoreboard &other); // 0x0072D730

    SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        GUIGeneralScoreboard_data; // +0xC0
};
} // namespace GUI
typedef char GUI__GUIGeneralScoreboard_off_GUIGeneralScoreboard_data
    [offsetof(GUI::GUIGeneralScoreboard, GUIGeneralScoreboard_data) == 0xC0 ? 1 : -1];
typedef char GUI__GUIGeneralScoreboard_size[sizeof(GUI::GUIGeneralScoreboard) == 0xDC ? 1 : -1];
