#include "GUI/DialogBoxClosedMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::DialogBoxClosedMessage::s_classInfo = {-1, 0};
unsigned int GUI::DialogBoxClosedMessage::GetType::s_guard;

// From src/GUI/0x004B24A0_GUI_DialogBoxClosedMessage_GetType.cpp
// FUNCTION: 0x004B24A0
void *GUI::DialogBoxClosedMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x004B24D0_GUI_DialogBoxClosedMessage_InitType.cpp
// FUNCTION: 0x004B24D0
void GUI::DialogBoxClosedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x004B3330_GUI_DialogBoxClosedMessage_Clone.cpp
// FUNCTION: 0x004B3330
void *GUI::DialogBoxClosedMessage::Clone()
{
    DialogBoxClosedMessage *p = new DialogBoxClosedMessage(*this);
    return p;
}

// From src/GUI/0x004B33A0_GUI_DialogBoxClosedMessage_GetName.cpp
// FUNCTION: 0x004B33A0
void *GUI::DialogBoxClosedMessage::GetName()
{
    static ECBase::ECString s_name(L"DialogBoxClosedMessage");
    return &s_name;
}

// From src/GUI/0x00607F90_GUI_DialogBoxClosedMessage_CreateDefault.cpp
// FUNCTION: 0x00607F90
void *GUI::DialogBoxClosedMessage::Create()
{
    return new DialogBoxClosedMessage();
}
