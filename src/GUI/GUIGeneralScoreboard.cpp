// The original translation unit of the object 0x0072C210..0x0072DE80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GUI/GUIChampionshipScoreboard.h"
#include "GUI/ChampionshipScoreboardEntry.h"
#include "SmartData/TokenManager.h"
#include "ECBase/ECDynArrayOps.h"

Messages::ClassInfo GUI::GUIChampionshipScoreboard::s_classInfo = {-1, 0};

#include <GUI/GeneralScoreboardEntry.h>
#include "GUI/GUIGeneralScoreboard.h"
#include "GUI/GUIScene.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/ObserverNotification.h"

Messages::ClassInfo GUI::GUIGeneralScoreboard::s_classInfo = {-1, 0};

#undef GetClassInfo
#undef RegisterClass
#include "GUI/GUITactics.h"

Messages::ClassInfo GUI::GUITactics::s_classInfo = {-1, 0};

#include "GUI/GUIChanters.h"

// FUNCTION: 0x0072C210
void GUI::GUIChampionshipScoreboard::ForScript_SetChampionshipScoreboardEntry(unsigned int index,
                                                                              const ECBase::ECString &name, bool winner,
                                                                              bool isPlayer)
{
    if (index < 0x1f)
    {
        ECBase::ECDynArray<ChampionshipScoreboardEntry *> *arr = GUIChampionshipScoreboard_data.GetValueAddress();
        (*arr->GetOrDefault(index))->name.Set(name);
        (*arr->GetOrDefault(index))->winner.Set(winner);
        (*arr->GetOrDefault(index))->isPlayer.Set(isPlayer);
    }
}

// From
// src/GUI/0x0072C2D0_GUI_ChampionshipScoreboardEntry_ChampionshipScoreboardEntry.cpp
// FUNCTION: 0x0072C2D0
GUI::ChampionshipScoreboardEntry::ChampionshipScoreboardEntry()
    : name(ECBase::ECString()), winner(false), isPlayer(false)
{
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Winner", &winner);
    AddNamedMember(L"IsPlayer", &isPlayer);
}

// From
// src/GUI/0x0072C4E0_GUI_ChampionshipScoreboardEntry_ChampionshipScoreboardEntry.cpp
// FUNCTION: 0x0072C4E0 GUI::ChampionshipScoreboardEntry::~ChampionshipScoreboardEntry
void EmitChampionshipScoreboardEntryDestructor(GUI::ChampionshipScoreboardEntry *object)
{
    object->GUI::ChampionshipScoreboardEntry::~ChampionshipScoreboardEntry();
}

// FUNCTION: 0x0072C890
GUI::GUIChampionshipScoreboard::GUIChampionshipScoreboard()
    : GUIScene(L"ChampionshipScoreboard", L"ChampionshipScoreboard", 5, 0, 0),
      GUIChampionshipScoreboard_data(ECBase::ECDynArray<ChampionshipScoreboardEntry *>(0))
{
    ECBase::ECDynArray<ChampionshipScoreboardEntry *> *entries = GUIChampionshipScoreboard_data.GetValueAddress();
    entries->ReserveIfAboveSize(31);
    for (int remaining = 31; remaining != 0; --remaining)
    {
        entries->push_back(new ChampionshipScoreboardEntry);
    }
    SmartData::TokenManager::Get()->RegisterToken(L"ChampionshipScoreboard", this);
    AddNamedMember(L"Entries", &GUIChampionshipScoreboard_data);
}

// FUNCTION: 0x0072CB40
Messages::ClassInfo *GUI::GUIChampionshipScoreboard::GetClassInfo()
{
    return StaticClassInfo();
}

// The executable leaves the return value unspecified when the class is already
// registered.
// FUNCTION: 0x0072CB70
void GUI::GUIChampionshipScoreboard::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0072CC30
GUI::GUIChampionshipScoreboard::GUIChampionshipScoreboard(const GUIChampionshipScoreboard &other)
    : GUIScene(other), GUIChampionshipScoreboard_data(other.GUIChampionshipScoreboard_data)
{
}

// FUNCTION: 0x0072CCB0
GUI::GUIChampionshipScoreboard::~GUIChampionshipScoreboard()
{
    GUIChampionshipScoreboard_data.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x0072CD40
SmartData::SmartObject *GUI::GUIChampionshipScoreboard::Clone()
{
    return new GUIChampionshipScoreboard(*this);
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// From src/GUI/0x0072CDD0_GUI_GeneralScoreboardEntry_GeneralScoreboardEntry.cpp
// FUNCTION: 0x0072CDD0
GUI::GeneralScoreboardEntry::GeneralScoreboardEntry()
    : attr58(ECBase::ECString()), attr80(0), attr90(0), attrA0(0), attrB0(false), attrC0(false)
{
    AddNamedMember(L"Name", &attr58);
    AddNamedMember(L"Victories", &attr80);
    AddNamedMember(L"Defeats", &attr90);
    AddNamedMember(L"Fatalities", &attrA0);
    AddNamedMember(L"Qualified", &attrB0);
    AddNamedMember(L"Dead", &attrC0);
}

// From src/GUI/0x0072D140_GUI_GeneralScoreboardEntry_GeneralScoreboardEntry.cpp
// FUNCTION: 0x0072D140 GUI::GeneralScoreboardEntry::~GeneralScoreboardEntry
void EmitGeneralScoreboardEntryDestructor(GUI::GeneralScoreboardEntry *object)
{
    object->GUI::GeneralScoreboardEntry::~GeneralScoreboardEntry();
}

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
void GUI::GUIGeneralScoreboard::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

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

// FUNCTION: 0x0072DA00
GUI::GUITactics::GUITactics() : GUIScene(L"Tactics", L"Tactics", 3, 8, 0)
{
    showCount = 0;
}

// FUNCTION: 0x0072DAC0
GUI::GUITactics::~GUITactics()
{
}

// FUNCTION: 0x0072DAE0
void GUI::GUITactics::OnShow()
{
    GUIScene::OnShow();
    ++showCount;
}

// FUNCTION: 0x0072DB00
void GUI::GUITactics::Close()
{
    GUIScene::Close();
}

// FUNCTION: 0x0072DB40
Messages::ClassInfo *GUI::GUITactics::GetClassInfo()
{
    return StaticClassInfo();
}

// The inherited return type is int. This override leaves EAX unspecified when
// already registered.
// FUNCTION: 0x0072DB90
void GUI::GUITactics::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
            SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x0072DBD0
SmartData::SmartObject *GUI::GUITactics::Clone()
{
    return new GUITactics(*this);
}

// FUNCTION: 0x0072DC60
GUI::GUIChanters::GUIChanters() : GUIScene(L"Chanters", L"Chanters", 3, 0, 0)
{
}

// FUNCTION: 0x0072DD20
GUI::GUIChanters::~GUIChanters()
{
}

Messages::ClassInfo GUI::GUIChanters::s_classInfo = {-1, 0};

// From src/GUI/0x0072DD70_GUI_GUIChanters_GetClassInfo.cpp
// FUNCTION: 0x0072DD70
Messages::ClassInfo *GUI::GUIChanters::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x0072DDC0_GUI_GUIChanters_RegisterClass.cpp
// The executable leaves the return value unspecified when the class is already
// registered.
// FUNCTION: 0x0072DDC0
void GUI::GUIChanters::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0072DE00
SmartData::SmartObject *GUI::GUIChanters::Clone()
{
    return new GUIChanters(*this);
}
