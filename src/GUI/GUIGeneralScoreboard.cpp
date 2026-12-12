#include "PCH/GUIPCH.h"
#include "GUI/GUIGeneralScoreboard.h"
#include "GUI/GeneralScoreboardEntry.h"
#include "SmartData/TokenManager.h"
#include "SmartData/IndexedPointerArrayTraits.h"

Messages::ClassInfo GUI::GUIGeneralScoreboard::s_classInfo = {-1, 0};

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

// FUNCTION: 0x0072D140 GUI::GeneralScoreboardEntry::~GeneralScoreboardEntry

// FUNCTION: 0x0072D210 SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0072D290 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >::GetMemberName
// FUNCTION: 0x0072D310 SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0072D330 SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0072D360 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *> >::GetValue

// FUNCTION: 0x0072D3C0 SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072D440
GUI::GUIGeneralScoreboard::GUIGeneralScoreboard()
    : GUIScene(L"GeneralScoreboard", L"GeneralScoreboard", 5, 0, 0),
      entries(ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>(0))
{
    SmartData::TokenManager::Get()->RegisterToken(L"GeneralScoreboard", this);
    AddNamedMember(L"Entries", &entries);
}

// FUNCTION: 0x0072D610 [thunk]:GUI::GUIGeneralScoreboard::`vector deleting destructor'
// FUNCTION: 0x0072D620 [thunk]:GUI::GUIGeneralScoreboard::`vector deleting destructor'
// FUNCTION: 0x0072D630 [thunk]:GUI::GUIGeneralScoreboard::`vector deleting destructor'

// FUNCTION: 0x0072D640 GUI::GUIGeneralScoreboard::GetClassInfo

// FUNCTION: 0x0072D670 GUI::GUIGeneralScoreboard::RegisterClass

// FUNCTION: 0x0072D6B0 SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0072D730 GUI::GUIGeneralScoreboard::GUIGeneralScoreboard

// FUNCTION: 0x0072D7B0
GUI::GUIGeneralScoreboard::~GUIGeneralScoreboard()
{
    entries.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x0072D840
void GUI::GUIGeneralScoreboard::Close()
{
    GUI::GUIScene::Close();
    entries.GetValueAddress()->DestroyAll(0);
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
    entries.GetValueAddress()->push_back(entry);
    entries.NotifyObservers();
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

// FUNCTION: 0x0072D9E0 GUI::GUIGeneralScoreboard::`scalar deleting destructor'
