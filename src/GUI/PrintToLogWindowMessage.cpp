#include "../../include/GUI/PrintToLogWindowMessage.h"
#include "VC8StringOperations.h"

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
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void* p);
};

extern std::wstring g_emptyString;

// From src/GUI/0x00518360_GUI_PrintToLogWindowMessage_PrintToLogWindowMessage.cpp
// FUNCTION: 0x00518360
GUI::PrintToLogWindowMessage::PrintToLogWindowMessage(const std::wstring& text, const std::wstring& logType, bool flag)
    : text4(text), text20(logType)
{
    unk3C = flag;
}

// From src/GUI/0x005183E0_GUI_PrintToLogWindowMessage_PrintToLogWindowMessage_constPrintToLogWindowMessage.cpp
// FUNCTION: 0x005183E0
GUI::PrintToLogWindowMessage::PrintToLogWindowMessage(const PrintToLogWindowMessage& other)
    : GUI::GUIMessage(other), text4(other.text4), text20(other.text20), unk3C(other.unk3C)
{
}

namespace GUI { class __declspec(novtable) PrintToLogWindowMessage; }

// From src/GUI/0x00518460_GUI_PrintToLogWindowMessage_PrintToLogWindowMessage.cpp
// FUNCTION: 0x00518460
GUI::PrintToLogWindowMessage::~PrintToLogWindowMessage()
{
}

// From src/GUI/0x005185F0_GUI_PrintToLogWindowMessage_GetType.cpp
// FUNCTION: 0x005185F0
void* GUI::PrintToLogWindowMessage::GetType()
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

// From src/GUI/0x00518630_GUI_PrintToLogWindowMessage_Clone.cpp
// FUNCTION: 0x00518630
void* GUI::PrintToLogWindowMessage::Clone()
{
    return new PrintToLogWindowMessage(*this);
}

// From src/GUI/0x005186A0_GUI_PrintToLogWindowMessage_InitType.cpp
// FUNCTION: 0x005186A0
void GUI::PrintToLogWindowMessage::InitType()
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

// From src/GUI/0x00518700_GUI_PrintToLogWindowMessage_Read.cpp
// FUNCTION: 0x00518700
void GUI::PrintToLogWindowMessage::Read(void* archive)
{
    ((Archive*)archive)->Slot5(&this->text4);
    ((Archive*)archive)->Slot5(&this->text20);
    ((Archive*)archive)->Slot13(&this->unk3C);
}

// From src/GUI/0x00525600_GUI_PrintToLogWindowMessage_CreateDefault.cpp
// FUNCTION: 0x00525600
void* GUI::PrintToLogWindowMessage::CreateDefault()
{
    return new PrintToLogWindowMessage(g_emptyString, g_emptyString, true);
}


