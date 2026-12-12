#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/ObserverNotification.h"
#include "GUI/GUIScene.h"
#include "ECBase/ECDynArray.h"
#include "GUI/TournamentScoreboardEntry.h"

namespace GUI
{
class GUITournamentScoreboard : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x0072BF80
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x0072C180
    virtual void RegisterClass();                // override slot 2, 0x0072BFB0
    virtual ~GUITournamentScoreboard();          // override slot 4, 0x0072C1F0
    void ForScript_SetTournamentScoreboardEntry(unsigned int index, const ECBase::ECString &name, bool defeated,
                                                bool isPlayer);    // 0x0072B690
    GUITournamentScoreboard();                                     // 0x0072BCD0
    GUITournamentScoreboard(const GUITournamentScoreboard &other); // 0x0072C070

    SmartData::Attribute<ECBase::ECDynArray<TournamentScoreboardEntry *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        entries; // +0xC0
};
} // namespace GUI
