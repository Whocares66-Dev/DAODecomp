#include "../../include/GUI/ShowJournalGUIMessage.h"

namespace Messages {
extern int s_classInfo[1];
}

struct ClassInfoStub {
    void *parent;
};

extern unsigned int DAT_00C33280;

extern ClassInfoStub DAT_00BFB4F0;

extern ClassInfoStub DAT_00BF0C2C;

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/GUI/0x00607080_GUI_ShowJournalGUIMessage_Create.cpp
// FUNCTION: 0x00607080
Messages::Message * GUI::ShowJournalGUIMessage::Create()
{
    return new GUI::ShowJournalGUIMessage();
}

// From src/GUI/0x006085D0_GUI_ShowJournalGUIMessage_GetType.cpp
// FUNCTION: 0x006085D0
void * GUI::ShowJournalGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        GUI::ShowJournalGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::ShowJournalGUIMessage::s_classInfo;
}

// From src/GUI/0x00608600_GUI_ShowJournalGUIMessage_Clone.cpp
// FUNCTION: 0x00608600
void * GUI::ShowJournalGUIMessage::Clone()
{
    return new GUI::ShowJournalGUIMessage(*this);
}

// From src/GUI/0x00608670_GUI_ShowJournalGUIMessage_InitType.cpp
// FUNCTION: 0x00608670
void * GUI::ShowJournalGUIMessage::InitType()
{
    if ((DAT_00C33280 & 1) == 0) {
        DAT_00C33280 = DAT_00C33280 | 1;
        DAT_00BFB4F0.parent = &DAT_00BF0C2C;
    }
    return (void *)0x1;
}

// From src/GUI/0x00608690_GUI_ShowJournalGUIMessage_GetName.cpp
// FUNCTION: 0x00608690
void * GUI::ShowJournalGUIMessage::GetName()
{
    static std::wstring s_name(L"ShowJournalGUIMessage");
    return &s_name;
}
