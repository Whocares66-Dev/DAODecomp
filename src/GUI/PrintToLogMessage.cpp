// The original translation unit of the object 0x00524FB0..0x00525170 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Messages/DataStream.h"
#include "GUI/PrintToConsoleMessage.h"

extern ECBase::ECString g_emptyString;

#include "ECBase/ECString.h"
#include "GUI/PrintToLogMessage.h"

Messages::ClassInfo GUI::PrintToLogMessage::s_classInfo = {-1, 0};

unsigned int GUI::PrintToLogMessage::GetType::s_guard;

// From src/GUI/0x00524FB0_GUI_PrintToConsoleMessage_PrintToConsoleMessage.cpp
// FUNCTION: 0x00524FB0
GUI::PrintToConsoleMessage::PrintToConsoleMessage(const ECBase::ECString &text, int kind, float seconds) : text(text)
{
    this->kind = kind;
    this->seconds = seconds;
}

// From
// src/GUI/0x00525020_GUI_PrintToConsoleMessage_PrintToConsoleMessage_constPrintToConsoleMessage.cpp
// FUNCTION: 0x00525020
GUI::PrintToConsoleMessage::PrintToConsoleMessage(const PrintToConsoleMessage &other)
    : GUI::GUIMessage(other), text(other.text)
{
    this->kind = other.kind;
    this->seconds = other.seconds;
}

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
