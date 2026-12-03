#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "GUI/PrintToLogMessage.h"

Messages::ClassInfo GUI::PrintToLogMessage::s_classInfo = {-1, 0};
unsigned int GUI::PrintToLogMessage::GetType::s_guard;

extern ECBase::ECString g_emptyString;

// From src/GUI/0x00525090_GUI_PrintToLogMessage_PrintToLogMessage.cpp
// FUNCTION: 0x00525090
GUI::PrintToLogMessage::PrintToLogMessage(const std::wstring &text, short level)
    : GUI::GUIMessage(), PrintToLogMessage_data(text), level(level)
{
}

// From
// src/GUI/0x00525100_GUI_PrintToLogMessage_PrintToLogMessage_constPrintToLogMessage.cpp
// FUNCTION: 0x00525100
GUI::PrintToLogMessage::PrintToLogMessage(const PrintToLogMessage &other)
    : GUI::GUIMessage(other), PrintToLogMessage_data(other.PrintToLogMessage_data), level(other.level)
{
}

// From src/GUI/0x00525590_GUI_PrintToLogMessage_CreateDefault.cpp
// FUNCTION: 0x00525590
void *GUI::PrintToLogMessage::Create()
{
    return new PrintToLogMessage(reinterpret_cast<const std::wstring &>(g_emptyString), 13);
}

// From src/GUI/0x00525980_GUI_PrintToLogMessage_GetType.cpp
// FUNCTION: 0x00525980
void *GUI::PrintToLogMessage::GetType()
{
    if ((GUI::PrintToLogMessage::GetType::s_guard & 1) == 0)
    {
        GUI::PrintToLogMessage::GetType::s_guard = GUI::PrintToLogMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x005259C0_GUI_PrintToLogMessage_Clone.cpp
// FUNCTION: 0x005259C0
void *GUI::PrintToLogMessage::Clone()
{
    return new PrintToLogMessage(*this);
}

// From src/GUI/0x00525A30_GUI_PrintToLogMessage_InitType.cpp
// FUNCTION: 0x00525A30
void GUI::PrintToLogMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUIMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (GUIMessage::GetType::s_guard & 1) == 0)
    {
        GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
        GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00525A90_GUI_PrintToLogMessage_Read.cpp
// FUNCTION: 0x00525A90
void GUI::PrintToLogMessage::Read(void *ar)
{
    ((Messages::DataStream *)ar)->ReadString(&this->PrintToLogMessage_data);
    ((Messages::DataStream *)ar)->ReadInt16(&this->level);
}
