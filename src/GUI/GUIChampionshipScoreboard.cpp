#include "PCH/GUIPCH.h"
#include "GUI/GUIChampionshipScoreboard.h"
#include "GUI/ChampionshipScoreboardEntry.h"
#include "SmartData/TokenManager.h"
#include "ECBase/ECDynArrayOps.h"

Messages::ClassInfo GUI::GUIChampionshipScoreboard::s_classInfo = {-1, 0};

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

// FUNCTION: 0x0072C580 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0072C600
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::GetMemberName(
    ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0072C680 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0072C6A0 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0072C6D0
template <>
void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::GetValue()
{
    GUI::ChampionshipScoreboardEntry **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x0072C810 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072CBB0 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

template <>
bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
