#pragma once
#include "NoWinClassMacros.h"
// Drafted by tools/gen_headers.py for GUI::GUITournamentScoreboard: verify and
// fix; every line is from what matched files prove.
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "GUI/GUIScene.h"
#include "TlkString.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
#include "GUI/TournamentScoreboardEntry.h"
namespace GUI
{
class TournamentScoreboardEntry;
}
class GUITournamentScoreboard;
namespace Messages
{
class ClassInfo;
}

namespace GUI
{
class GUITournamentScoreboard : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO_MEMBER(static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072BF80
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0072C180
    virtual void RegisterClass();                // override slot 2, 0x0072BFB0
    virtual ~GUITournamentScoreboard();          // override slot 4, 0x0072C1F0
    // virtual ~GUITournamentScoreboard();  // override slot 2 of the table at +8,
    // 0x0072BF60 (not declared: secondary table) virtual
    // ~GUITournamentScoreboard();  // override slot 1 of the table at +28,
    // 0x0072BF70 (not declared: secondary table) virtual
    // ~GUITournamentScoreboard();  // override slot 0 of the table at +32,
    // 0x0072BF50 (not declared: secondary table)
    void ForScript_SetTournamentScoreboardEntry(unsigned int index, const ECBase::ECString &name, bool defeated,
                                                bool isPlayer);    // 0x0072B690
    GUITournamentScoreboard();                                     // 0x0072BCD0
    GUITournamentScoreboard(const GUITournamentScoreboard &other); // 0x0072C070

    SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        GUITournamentScoreboard_data; // +0xC0
};
} // namespace GUI
typedef char GUI__GUITournamentScoreboard_off_GUITournamentScoreboard_data
    [offsetof(GUI::GUITournamentScoreboard, GUITournamentScoreboard_data) == 0xC0 ? 1 : -1];
typedef char GUI__GUITournamentScoreboard_size[sizeof(GUI::GUITournamentScoreboard) == 0xDC ? 1 : -1];
