#include "PCH/GUIPCH.h"
#include "GUI/GUIGeneralScoreboard.h"
#include "GUI/GeneralScoreboardEntry.h"
#include "GUI/GUIScene.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"
#include "ECBase/ECString.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/TokenManager.h"

Messages::ClassInfo GUI::GUIGeneralScoreboard::s_classInfo = {-1, 0};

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

// FUNCTION: 0x0072D210 SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0072D290 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >::GetMemberName
template <class A> ECBase::ECString *SmartData::IndexedPointerMemberLookup<A>::GetMemberName(A *, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0072D310 SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0072D330 SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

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

// FUNCTION: 0x0072D360 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >::GetValue
template <class T> SmartData::IAttribute *SmartData::PointerArrayMemberIteratorImpl<T>::GetValue()
{
    return PointerArrayAccess<T>::Get(view, index);
}

template <>
inline SmartData::InternalStorage<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >::InternalStorage(
    const ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> &initialValue)
    : value(initialValue)
{
}

// FUNCTION: 0x0072D3C0 SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072D440
GUI::GUIGeneralScoreboard::GUIGeneralScoreboard()
    : GUIScene(L"GeneralScoreboard", L"GeneralScoreboard", 5, 0, 0),
      GUIGeneralScoreboard_data(ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>(0))
{
    SmartData::TokenManager::Get()->RegisterToken(L"GeneralScoreboard", this);
    AddNamedMember(L"Entries", &GUIGeneralScoreboard_data);
}

// FUNCTION: 0x0072D640 GUI::GUIGeneralScoreboard::GetClassInfo

// FUNCTION: 0x0072D670 GUI::GUIGeneralScoreboard::RegisterClass

// FUNCTION: 0x0072D6B0 SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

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

template <>
bool SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
