#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUIChampionshipScoreboard: verify
// and fix; every line is from what matched files prove.
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "GUI/GUIScene.h"
#include "TlkString.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
#include "GUI/ChampionshipScoreboardEntry.h"
namespace GUI
{
class ChampionshipScoreboardEntry;
}
class GUIChampionshipScoreboard;
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUIChampionshipScoreboard : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x0072CB40
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x0072CD40
    virtual void RegisterClass()             // override slot 2, 0x0072CB70
    {
        if (StaticClassInfo()->id == -1)
        {
            if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUIChampionshipScoreboard(); // override slot 4, 0x0072CDB0
    // virtual ~GUIChampionshipScoreboard();  // override slot 2 of the table at
    // +8, 0x0072CB30 (not declared: secondary table) virtual
    // ~GUIChampionshipScoreboard();  // override slot 1 of the table at +28,
    // 0x0072CB10 (not declared: secondary table) virtual
    // ~GUIChampionshipScoreboard();  // override slot 0 of the table at +32,
    // 0x0072CB20 (not declared: secondary table)
    void ForScript_SetChampionshipScoreboardEntry(unsigned int index, const ECBase::ECString &name, bool winner,
                                                  bool isPlayer);      // 0x0072C210
    GUIChampionshipScoreboard();                                       // 0x0072C890
    GUIChampionshipScoreboard(const GUIChampionshipScoreboard &other); // 0x0072CC30

    SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        GUIChampionshipScoreboard_data; // +0xC0
};
} // namespace GUI
typedef char GUI__GUIChampionshipScoreboard_off_GUIChampionshipScoreboard_data
    [offsetof(GUI::GUIChampionshipScoreboard, GUIChampionshipScoreboard_data) == 0xC0 ? 1 : -1];
typedef char GUI__GUIChampionshipScoreboard_size[sizeof(GUI::GUIChampionshipScoreboard) == 0xDC ? 1 : -1];
