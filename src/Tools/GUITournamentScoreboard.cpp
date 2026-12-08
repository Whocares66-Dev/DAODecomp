// The original translation unit of the object 0x0072B690..0x0072C210 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "GUI/GUITournamentScoreboard.h"
#include "GUI/TournamentScoreboardEntry.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"
#include "SmartData/TokenManager.h"
#include "NoWinClassMacros.h"

Messages::ClassInfo GUI::GUITournamentScoreboard::s_classInfo = {-1, 0};

// From src/Scripting/0x0072B690_GUI_GUITournamentScoreboard_ForScript_SetTournamentScoreboardEntry.cpp
// FUNCTION: 0x0072B690
void GUI::GUITournamentScoreboard::ForScript_SetTournamentScoreboardEntry(unsigned int index,
                                                                          const ECBase::ECString &name, bool defeated,
                                                                          bool isPlayer)
{
    if (index < 0xf)
    {
        ECBase::ECDynArray<TournamentScoreboardEntry *> *entries = GUITournamentScoreboard_data.GetValueAddress();
        (*entries->GetOrDefault(index))->name.Set(name);
        (*entries->GetOrDefault(index))->defeated.Set(defeated);
        (*entries->GetOrDefault(index))->isPlayer.Set(isPlayer);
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

// FUNCTION: 0x0072B9B0 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetMemberName
template <class A> ECBase::ECString *SmartData::IndexedPointerMemberLookup<A>::GetMemberName(A *, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0072BA30 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0072BA50 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0072BA80 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberCount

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

// FUNCTION: 0x0072BAA0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::GetValue
template <class T> SmartData::IAttribute *SmartData::PointerArrayMemberIteratorImpl<T>::GetValue()
{
    return PointerArrayAccess<T>::Get(view, index);
}

// FUNCTION: 0x0072BB00 std::vector<?>::operator=

// FUNCTION: 0x0072BC30 ECBase::ECDynArray<?>::operator=

template <>
inline SmartData::InternalStorage<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::InternalStorage(
    const ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> &initialValue)
    : value(initialValue)
{
}

// FUNCTION: 0x0072BC50 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072BCD0
GUI::GUITournamentScoreboard::GUITournamentScoreboard()
    : GUIScene(L"TournamentScoreboard", L"TournamentScoreboard", 5, 0, 0),
      GUITournamentScoreboard_data(ECBase::ECDynArray<TournamentScoreboardEntry *>(0))
{
    ECBase::ECDynArray<TournamentScoreboardEntry *> *entries = GUITournamentScoreboard_data.GetValueAddress();
    entries->ReserveIfAboveSize(15);
    for (int remaining = 15; remaining != 0; --remaining)
    {
        entries->push_back(new TournamentScoreboardEntry);
    }
    SmartData::TokenManager::Get()->RegisterToken(L"TournamentScoreboard", this);
    AddNamedMember(L"Entries", &GUITournamentScoreboard_data);
}

// FUNCTION: 0x0072BF80
Messages::ClassInfo *GUI::GUITournamentScoreboard::GetClassInfo()
{
    return StaticClassInfo();
}

// The executable leaves the return value unspecified when the class is already
// registered.
// FUNCTION: 0x0072BFB0
void GUI::GUITournamentScoreboard::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (static_cast<Messages::ClassInfo *(*)(...)>(&GUIScene::GetClassInfo)()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
        }
    }
}

// FUNCTION: 0x0072BFF0 SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072C070
GUI::GUITournamentScoreboard::GUITournamentScoreboard(const GUITournamentScoreboard &other)
    : GUIScene(other), GUITournamentScoreboard_data(other.GUITournamentScoreboard_data)
{
}

// FUNCTION: 0x0072C0F0
GUI::GUITournamentScoreboard::~GUITournamentScoreboard()
{
    GUITournamentScoreboard_data.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x0072C180
SmartData::SmartObject *GUI::GUITournamentScoreboard::Clone()
{
    return new GUITournamentScoreboard(*this);
}

template <>
bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
