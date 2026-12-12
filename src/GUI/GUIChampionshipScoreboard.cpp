#include "PCH/GUIPCH.h"
#include "GUI/GUIChampionshipScoreboard.h"
#include "GUI/ChampionshipScoreboardEntry.h"
#include "SmartData/TokenManager.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/IndexedPointerArrayTraits.h"

Messages::ClassInfo GUI::GUIChampionshipScoreboard::s_classInfo = {-1, 0};

// FUNCTION: 0x0072C210
void GUI::GUIChampionshipScoreboard::ForScript_SetChampionshipScoreboardEntry(unsigned int index,
                                                                              const ECBase::ECString &name, bool winner,
                                                                              bool isPlayer)
{
    if (index < 0x1f)
    {
        ECBase::ECDynArray<ChampionshipScoreboardEntry *> *arr = entries.GetValueAddress();
        (*arr->GetOrDefault(index))->name.Set(name);
        (*arr->GetOrDefault(index))->winner.Set(winner);
        (*arr->GetOrDefault(index))->isPlayer.Set(isPlayer);
    }
}

// FUNCTION: 0x0072C2D0
GUI::ChampionshipScoreboardEntry::ChampionshipScoreboardEntry()
    : name(ECBase::ECString()), winner(false), isPlayer(false)
{
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Winner", &winner);
    AddNamedMember(L"IsPlayer", &isPlayer);
}

// FUNCTION: 0x0072C4E0 GUI::ChampionshipScoreboardEntry::~ChampionshipScoreboardEntry

// FUNCTION: 0x0072C580 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0072C600 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::GetMemberName
// FUNCTION: 0x0072C680 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0072C6A0 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0072C6D0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::GetValue

// FUNCTION: 0x0072C7E0 ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>::ReserveIfAboveSize

// FUNCTION: 0x0072C810 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072C890
GUI::GUIChampionshipScoreboard::GUIChampionshipScoreboard()
    : GUIScene(L"ChampionshipScoreboard", L"ChampionshipScoreboard", 5, 0, 0),
      entries(ECBase::ECDynArray<ChampionshipScoreboardEntry *>(0))
{
    ECBase::ECDynArray<ChampionshipScoreboardEntry *> *arr = entries.GetValueAddress();
    arr->ReserveIfAboveSize(31);
    for (int remaining = 31; remaining != 0; --remaining)
    {
        arr->push_back(new ChampionshipScoreboardEntry);
    }
    SmartData::TokenManager::Get()->RegisterToken(L"ChampionshipScoreboard", this);
    AddNamedMember(L"Entries", &entries);
}

// FUNCTION: 0x0072CB10 [thunk]:GUI::GUIChampionshipScoreboard::`vector deleting destructor'
// FUNCTION: 0x0072CB20 [thunk]:GUI::GUIChampionshipScoreboard::`vector deleting destructor'
// FUNCTION: 0x0072CB30 [thunk]:GUI::GUIChampionshipScoreboard::`vector deleting destructor'

// FUNCTION: 0x0072CB40 GUI::GUIChampionshipScoreboard::GetClassInfo

// FUNCTION: 0x0072CB70 GUI::GUIChampionshipScoreboard::RegisterClass

// FUNCTION: 0x0072CBB0 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072CC30 GUI::GUIChampionshipScoreboard::GUIChampionshipScoreboard

// FUNCTION: 0x0072CCB0
GUI::GUIChampionshipScoreboard::~GUIChampionshipScoreboard()
{
    entries.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x0072CD40
SmartData::SmartObject *GUI::GUIChampionshipScoreboard::Clone()
{
    return new GUIChampionshipScoreboard(*this);
}

// FUNCTION: 0x0072CDB0 GUI::GUIChampionshipScoreboard::`scalar deleting destructor'
