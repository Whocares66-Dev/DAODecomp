#include "GUI/GUIGeneralScoreboard.h"
#include "GUI/GeneralScoreboardEntry.h"
#include "GUI/GUIScene.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUIGeneralScoreboard::s_classInfo = {-1, 0};

#pragma warning(disable : 4716)

#undef GetClassInfo
#undef RegisterClass

// FUNCTION: 0x0072D440
GUI::GUIGeneralScoreboard::GUIGeneralScoreboard()
    : GUIScene(L"GeneralScoreboard", L"GeneralScoreboard", 5, 0, 0),
      GUIGeneralScoreboard_data(ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>(0))
{
    SmartData::TokenManager::Get()->RegisterToken(L"GeneralScoreboard", this);
    AddNamedMember(L"Entries", &GUIGeneralScoreboard_data);
}

// FUNCTION: 0x0072D640
Messages::ClassInfo *GUI::GUIGeneralScoreboard::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072D670
int GUI::GUIGeneralScoreboard::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
} // HACK(0x0072D670): no return (C4716/C4715 off), the result is what EAX holds, as in the exe

// FUNCTION: 0x0072D730
GUI::GUIGeneralScoreboard::GUIGeneralScoreboard(const GUIGeneralScoreboard &other)
    : GUIScene(other), GUIGeneralScoreboard_data(other.GUIGeneralScoreboard_data)
{
}

// FUNCTION: 0x0072D7B0
GUI::GUIGeneralScoreboard::~GUIGeneralScoreboard()
{
    GUIGeneralScoreboard_data.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x0072D840
void GUI::GUIGeneralScoreboard::Close()
{
    GUI::GUIScene::Close();
    GUIGeneralScoreboard_data.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x0072D860
void GUI::GUIGeneralScoreboard::ForScript_AddGeneralScoreboardEntry(const ECBase::ECString &name, int a, int b, int c,
                                                                    bool d, bool e)
{
    GeneralScoreboardEntry *entry = new GeneralScoreboardEntry();
    entry->attr58.Set(name);
    entry->attr80.Set(a);
    entry->attr90.Set(b);
    entry->attrA0.Set(c);
    entry->attrB0.Set(d);
    entry->attrC0.Set(e);
    GUIGeneralScoreboard_data.GetValueAddress()->push_back(entry);
    GUIGeneralScoreboard_data.NotifyObservers();
}

// FUNCTION: 0x0072D970
SmartData::SmartObject *GUI::GUIGeneralScoreboard::Clone()
{
    return new GUIGeneralScoreboard(*this);
}

// the exe folds this body with GUI::GUIArmyControl::OnShow (0x0072B2A0)
void GUI::GUIGeneralScoreboard::OnShow()
{
    GUIScene::OnShow();
}
