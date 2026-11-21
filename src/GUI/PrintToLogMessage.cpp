#include "../../include/GUI/PrintToLogMessage.h"

extern std::wstring g_emptyString;

extern unsigned int DAT_00C313B8;

class Archive {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* p);
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11(void* p);
};

// From src/GUI/0x00525090_GUI_PrintToLogMessage_PrintToLogMessage.cpp
// FUNCTION: 0x00525090
GUI::PrintToLogMessage::PrintToLogMessage(const std::wstring& text, short level)
    : GUI::GUIMessage(), PrintToLogMessage_data(text), level(level)
{
}

// From src/GUI/0x00525100_GUI_PrintToLogMessage_PrintToLogMessage_constPrintToLogMessage.cpp
// FUNCTION: 0x00525100
GUI::PrintToLogMessage::PrintToLogMessage(const PrintToLogMessage& other)
    : GUI::GUIMessage(other), PrintToLogMessage_data(other.PrintToLogMessage_data), level(other.level)
{
}

// From src/GUI/0x00525590_GUI_PrintToLogMessage_CreateDefault.cpp
// FUNCTION: 0x00525590
void* GUI::PrintToLogMessage::CreateDefault()
{
    return new PrintToLogMessage(g_emptyString, 13);
}

// From src/GUI/0x00525980_GUI_PrintToLogMessage_GetType.cpp
// FUNCTION: 0x00525980
void* GUI::PrintToLogMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C313B8 & 1) == 0) {
            DAT_00C313B8 = DAT_00C313B8 | 1;
            GUI::GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUI::GUIMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x005259C0_GUI_PrintToLogMessage_Clone.cpp
// FUNCTION: 0x005259C0
GUI::PrintToLogMessage* GUI::PrintToLogMessage::Clone()
{
    return new PrintToLogMessage(*this);
}

// From src/GUI/0x00525A30_GUI_PrintToLogMessage_InitType.cpp
// FUNCTION: 0x00525A30
void GUI::PrintToLogMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((GUIMessage::GetType::s_guard & 1) == 0) {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUIMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (GUIMessage::GetType::s_guard & 1) == 0) {
        GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
        GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00525A90_GUI_PrintToLogMessage_Read.cpp
// FUNCTION: 0x00525A90
void GUI::PrintToLogMessage::Read(void* ar)
{
    ((Archive*)ar)->Slot5(&this->PrintToLogMessage_data);
    ((Archive*)ar)->Slot11(&this->level);
}
