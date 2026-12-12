#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "GUI/GUIScene.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "GUI/ChampionshipScoreboardEntry.h"

namespace GUI
{
class GUIChampionshipScoreboard : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x0072CB40
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x0072CD40
    virtual void RegisterClass()             // override slot 2, 0x0072CB70
    {
        if (StaticClassInfo()->id == -1)
        {
            if (GUIScene::StaticClassInfo()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUIChampionshipScoreboard(); // override slot 4, 0x0072CDB0
    void ForScript_SetChampionshipScoreboardEntry(unsigned int index, const ECBase::ECString &name, bool winner,
                                                  bool isPlayer); // 0x0072C210
    GUIChampionshipScoreboard();                                  // 0x0072C890

    SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>, SmartData::IndexedPointerMemberLookup>
        entries; // +0xC0
};
} // namespace GUI
