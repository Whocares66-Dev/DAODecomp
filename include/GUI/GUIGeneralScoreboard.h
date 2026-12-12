#pragma once
#include "NoWinClassMacros.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GUI/GUIScene.h"
#include "GUI/GeneralScoreboardEntry.h"

namespace GUI
{
class GUIGeneralScoreboard : public GUI::GUIScene
{
  public:
    DAO_DECLARE_CLASS_INFO(GUIScene::StaticClassInfo())
    virtual Messages::ClassInfo *GetClassInfo() // override slot 0, 0x0072D640
    {
        return StaticClassInfo();
    }
    virtual SmartData::SmartObject *Clone(); // override slot 1, 0x0072D970
    virtual void RegisterClass()             // override slot 2, 0x0072D670
    {
        if (StaticClassInfo()->id == -1)
        {
            if (GUIScene::StaticClassInfo()->id == -1)
            {
                SmartData::SmartObject::RegisterClass();
            }
        }
    }
    virtual ~GUIGeneralScoreboard(); // override slot 4, 0x0072D9E0
    virtual void OnShow();           // override slot 5, 0x0072B2A0
    virtual void Close();            // override slot 6, 0x0072D840
    void ForScript_AddGeneralScoreboardEntry(const ECBase::ECString &name, int a, int b, int c, bool d,
                                             bool e); // 0x0072D860
    GUIGeneralScoreboard();                           // 0x0072D440

    SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>, SmartData::IndexedPointerMemberLookup>
        entries; // +0xC0
};
} // namespace GUI
