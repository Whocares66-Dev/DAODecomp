#include <GUI/GeneralScoreboardEntry.h>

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
