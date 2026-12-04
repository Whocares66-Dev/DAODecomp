#include "GUI/ShowJournalGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::ShowJournalGUIMessage::s_classInfo = {-1, 0};
unsigned int GUI::ShowJournalGUIMessage::GetType::s_guard;

namespace Messages
{
extern int s_classInfo[1];
}

struct ClassInfoStub
{
    void *parent;
};

// From src/GUI/0x00607080_GUI_ShowJournalGUIMessage_Create.cpp
// FUNCTION: 0x00607080
Messages::Message *GUI::ShowJournalGUIMessage::Create()
{
    return new GUI::ShowJournalGUIMessage();
}

// From src/GUI/0x006085D0_GUI_ShowJournalGUIMessage_GetType.cpp
// FUNCTION: 0x006085D0
void *GUI::ShowJournalGUIMessage::GetType()
{
    if ((GUI::ShowJournalGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowJournalGUIMessage::GetType::s_guard = GUI::ShowJournalGUIMessage::GetType::s_guard | 1;
        GUI::ShowJournalGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::ShowJournalGUIMessage::s_classInfo;
}

// From src/GUI/0x00608600_GUI_ShowJournalGUIMessage_Clone.cpp
// FUNCTION: 0x00608600
void *GUI::ShowJournalGUIMessage::Clone()
{
    return new GUI::ShowJournalGUIMessage(*this);
}

// From src/GUI/0x00608670_GUI_ShowJournalGUIMessage_InitType.cpp
// FUNCTION: 0x00608670
void GUI::ShowJournalGUIMessage::InitType()
{
    if ((GUI::ShowJournalGUIMessage::GetType::s_guard & 1) == 0)
    {
        GUI::ShowJournalGUIMessage::GetType::s_guard = GUI::ShowJournalGUIMessage::GetType::s_guard | 1;
        GUI::ShowJournalGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00608690_GUI_ShowJournalGUIMessage_GetName.cpp
// FUNCTION: 0x00608690
void *GUI::ShowJournalGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowJournalGUIMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void GUI::ShowJournalGUIMessage::Read(void *)
{
}
