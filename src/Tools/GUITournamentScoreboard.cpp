#include "PCH/GamePCH.h"
#include "GUI/GUITournamentScoreboard.h"
#include "GUI/TournamentScoreboardEntry.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/TokenManager.h"
#include "NoWinClassMacros.h"
#include "SmartData/IndexedPointerArrayTraits.h"

Messages::ClassInfo GUI::GUITournamentScoreboard::s_classInfo = {-1, 0};

// From src/Scripting/0x0072B690_GUI_GUITournamentScoreboard_ForScript_SetTournamentScoreboardEntry.cpp
// FUNCTION: 0x0072B690
void GUI::GUITournamentScoreboard::ForScript_SetTournamentScoreboardEntry(unsigned int index,
                                                                          const ECBase::ECString &name, bool defeated,
                                                                          bool isPlayer)
{
    if (index < 0xf)
    {
        ECBase::ECDynArray<TournamentScoreboardEntry *> *items = entries.GetValueAddress();
        (*items->GetOrDefault(index))->name.Set(name);
        (*items->GetOrDefault(index))->defeated.Set(defeated);
        (*items->GetOrDefault(index))->isPlayer.Set(isPlayer);
    }
}

// FUNCTION: 0x0072B750
GUI::TournamentScoreboardEntry::TournamentScoreboardEntry() : name(ECBase::ECString()), defeated(false), isPlayer(false)
{
    AddNamedMember(L"Name", &name);
    AddNamedMember(L"Defeated", &defeated);
    AddNamedMember(L"IsPlayer", &isPlayer);
}

// FUNCTION: 0x0072B930 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0072B9A0 [thunk]:SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`vector deleting destructor'

// FUNCTION: 0x0072B9B0 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetMemberName
// FUNCTION: 0x0072BA30 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0072BA50 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0072BA80 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberCount

// FUNCTION: 0x0072BAA0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetValue
// FUNCTION: 0x0072BAE0 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::`scalar deleting destructor'

// FUNCTION: 0x0072BB00 std::vector<GUI::TournamentScoreboardEntry *>::operator=

// FUNCTION: 0x0072BC30 ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>::operator=

// FUNCTION: 0x0072BC50 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072BCD0
GUI::GUITournamentScoreboard::GUITournamentScoreboard()
    : GUIScene(L"TournamentScoreboard", L"TournamentScoreboard", 5, 0, 0),
      entries(ECBase::ECDynArray<TournamentScoreboardEntry *>(0))
{
    ECBase::ECDynArray<TournamentScoreboardEntry *> *items = entries.GetValueAddress();
    items->ReserveIfAboveSize(15);
    for (int remaining = 15; remaining != 0; --remaining)
    {
        items->push_back(new TournamentScoreboardEntry);
    }
    SmartData::TokenManager::Get()->RegisterToken(L"TournamentScoreboard", this);
    AddNamedMember(L"Entries", &entries);
}

// FUNCTION: 0x0072BF50 [thunk]:GUI::GUITournamentScoreboard::`vector deleting destructor'
// FUNCTION: 0x0072BF60 [thunk]:GUI::GUITournamentScoreboard::`vector deleting destructor'
// FUNCTION: 0x0072BF70 [thunk]:GUI::GUITournamentScoreboard::`vector deleting destructor'

// FUNCTION: 0x0072BF80
Messages::ClassInfo *GUI::GUITournamentScoreboard::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0072BFB0
void GUI::GUITournamentScoreboard::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GUIScene::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0072BFF0 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072C070
GUI::GUITournamentScoreboard::GUITournamentScoreboard(const GUITournamentScoreboard &other)
    : GUIScene(other), entries(other.entries)
{
}

// FUNCTION: 0x0072C0F0
GUI::GUITournamentScoreboard::~GUITournamentScoreboard()
{
    entries.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x0072C180
SmartData::SmartObject *GUI::GUITournamentScoreboard::Clone()
{
    return new GUITournamentScoreboard(*this);
}

// FUNCTION: 0x0072C1F0 GUI::GUITournamentScoreboard::`scalar deleting destructor'

// FUNCTION: 0x00AD7820 `SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetMemberName'::`2'::`dynamic atexit destructor for 's_name''
