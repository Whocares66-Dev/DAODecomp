#include "Messages/DataStream.h"
#include "ECBase/ECString.h"
#include "GUI/PrintToLogWindowMessage.h"
#include "VC8StringOperations.h"

Messages::ClassInfo GUI::PrintToLogWindowMessage::s_classInfo = {-1, 0};
unsigned int GUI::PrintToLogWindowMessage::GetType::s_guard;
Messages::ClassInfo GUI::GUIMessage::s_classInfo = {-1, 0};
unsigned int GUI::GUIMessage::GetType::s_guard;

extern ECBase::ECString g_emptyString;

// From
// src/GUI/0x00518360_GUI_PrintToLogWindowMessage_PrintToLogWindowMessage.cpp
// FUNCTION: 0x00518360
GUI::PrintToLogWindowMessage::PrintToLogWindowMessage(const std::wstring &text, const std::wstring &logType, bool flag)
    : text4(text), text20(logType)
{
    this->flag = flag;
}

// From
// src/GUI/0x005183E0_GUI_PrintToLogWindowMessage_PrintToLogWindowMessage_constPrintToLogWindowMessage.cpp
// FUNCTION: 0x005183E0
GUI::PrintToLogWindowMessage::PrintToLogWindowMessage(const PrintToLogWindowMessage &other)
    : GUI::GUIMessage(other), text4(other.text4), text20(other.text20), flag(other.flag)
{
}

namespace GUI
{
class __declspec(novtable) PrintToLogWindowMessage;
}

// From
// src/GUI/0x00518460_GUI_PrintToLogWindowMessage_PrintToLogWindowMessage.cpp
// FUNCTION: 0x00518460
GUI::PrintToLogWindowMessage::~PrintToLogWindowMessage()
{
}

// From src/GUI/0x005185F0_GUI_PrintToLogWindowMessage_GetType.cpp
// FUNCTION: 0x005185F0
void *GUI::PrintToLogWindowMessage::GetType()
{
    if ((GUI::PrintToLogWindowMessage::GetType::s_guard & 1) == 0)
    {
        GUI::PrintToLogWindowMessage::GetType::s_guard = GUI::PrintToLogWindowMessage::GetType::s_guard | 1;
        if ((GUI::GUIMessage::GetType::s_guard & 1) == 0)
        {
            GUI::GUIMessage::GetType::s_guard = GUI::GUIMessage::GetType::s_guard | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00518630_GUI_PrintToLogWindowMessage_Clone.cpp
// FUNCTION: 0x00518630
void *GUI::PrintToLogWindowMessage::Clone()
{
    return new PrintToLogWindowMessage(*this);
}

// From src/GUI/0x005186A0_GUI_PrintToLogWindowMessage_InitType.cpp
// FUNCTION: 0x005186A0
void GUI::PrintToLogWindowMessage::InitType()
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

// From src/GUI/0x00518700_GUI_PrintToLogWindowMessage_Read.cpp
// FUNCTION: 0x00518700
void GUI::PrintToLogWindowMessage::Read(void *archive)
{
    ((Messages::DataStream *)archive)->ReadString(&text4);
    ((Messages::DataStream *)archive)->ReadString(&text20);
    ((Messages::DataStream *)archive)->ReadBool(&flag);
}

// From src/GUI/0x00525600_GUI_PrintToLogWindowMessage_CreateDefault.cpp
// FUNCTION: 0x00525600
void *GUI::PrintToLogWindowMessage::Create()
{
    return new PrintToLogWindowMessage(reinterpret_cast<const std::wstring &>(g_emptyString),
                                       reinterpret_cast<const std::wstring &>(g_emptyString), true);
}
