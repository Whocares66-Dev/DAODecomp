#include "../../include/GUI/PrintToConsoleMessage.h"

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
    virtual void Slot7(void* p);
    virtual void Slot8();
    virtual void Slot9(void* p);
    virtual void Slot10();
    virtual void Slot11(void* p);
};

// From src/GUI/0x00524FB0_GUI_PrintToConsoleMessage_PrintToConsoleMessage.cpp
// FUNCTION: 0x00524FB0
GUI::PrintToConsoleMessage::PrintToConsoleMessage(const std::wstring& text, int kind, float seconds)
    : text(text)
{
    this->kind = kind;
    this->seconds = seconds;
}

// From src/GUI/0x00525020_GUI_PrintToConsoleMessage_PrintToConsoleMessage_constPrintToConsoleMessage.cpp
// FUNCTION: 0x00525020
GUI::PrintToConsoleMessage::PrintToConsoleMessage(const PrintToConsoleMessage& other)
    : GUI::GUIMessage(other), text(other.text)
{
    this->kind = other.kind;
    this->seconds = other.seconds;
}

// From src/GUI/0x00525510_GUI_PrintToConsoleMessage_Create.cpp
// FUNCTION: 0x00525510
void* GUI::PrintToConsoleMessage::Create()
{
    return new GUI::PrintToConsoleMessage(g_emptyString, 2, 5.0f);
}

// From src/GUI/0x00525830_GUI_PrintToConsoleMessage_GetType.cpp
// FUNCTION: 0x00525830
void* GUI::PrintToConsoleMessage::GetType()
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

// From src/GUI/0x00525870_GUI_PrintToConsoleMessage_Clone.cpp
// FUNCTION: 0x00525870
void* GUI::PrintToConsoleMessage::Clone()
{
    return new GUI::PrintToConsoleMessage(*this);
}

// From src/GUI/0x005258E0_GUI_PrintToConsoleMessage_InitType.cpp
// FUNCTION: 0x005258E0
void GUI::PrintToConsoleMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((GUIMessage::GetType::s_guard & 1) == 0) {
            GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
            GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &GUIMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((GUIMessage::GetType::s_guard & 1) == 0)) {
        GUIMessage::GetType::s_guard = GUIMessage::GetType::s_guard | 1;
        GUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00525940_GUI_PrintToConsoleMessage_Read.cpp
// FUNCTION: 0x00525940
void GUI::PrintToConsoleMessage::Read(void* ar)
{
    ((Archive*)ar)->Slot5(&this->text);
    ((Archive*)ar)->Slot9(&this->kind);
    ((Archive*)ar)->Slot7(&this->seconds);
}
