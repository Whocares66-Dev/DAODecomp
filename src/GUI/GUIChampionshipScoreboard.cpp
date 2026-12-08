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

// FUNCTION: 0x0072C580 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0072C600 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::GetMemberName
template <class A> ECBase::ECString *SmartData::IndexedPointerMemberLookup<A>::GetMemberName(A *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0072C680 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0072C6A0 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

namespace
{
template <class T> struct PointerArrayAccess
{
    static SmartData::IAttribute *Get(T *v, unsigned int i)
    {
        return SmartData::IndexedPointerObjectTraits<T>::GetAt(v, i);
    }
};

template <class E> struct PointerArrayAccess<ECBase::ECDynArray<E> >
{
    static SmartData::IAttribute *Get(ECBase::ECDynArray<E> *v, unsigned int i)
    {
        E *p = v->GetOrDefault(i);
        if (*p != 0)
            return static_cast<SmartData::IAttribute *>(*p);
        return 0;
    }
};
} // namespace

// FUNCTION: 0x0072C6D0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::GetValue
template <class T> SmartData::IAttribute *SmartData::PointerArrayMemberIteratorImpl<T>::GetValue()
{
    return PointerArrayAccess<T>::Get(view, index);
}

template <>
inline SmartData::InternalStorage<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::InternalStorage(
    const ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> &initialValue)
    : value(initialValue)
{
}

// FUNCTION: 0x0072C7E0 ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>::ReserveIfAboveSize

// FUNCTION: 0x0072C810 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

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

// FUNCTION: 0x0072CB40 GUI::GUIChampionshipScoreboard::GetClassInfo

// FUNCTION: 0x0072CB70 GUI::GUIChampionshipScoreboard::RegisterClass

// FUNCTION: 0x0072CBB0 SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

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

template <>
bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
