#include "../../include/GUI/GoToLevelUpMessage.h"

void* operator_new(unsigned int size);

class Archive {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8(void* p);
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void* p);
};

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/GUI/0x006076F0_GUI_GoToLevelUpMessage_CreateDefault.cpp
// FUNCTION: 0x006076F0
void* GUI::GoToLevelUpMessage::CreateDefault()
{
    return new GoToLevelUpMessage();
}

// From src/GUI/0x006095C0_GUI_GoToLevelUpMessage_GetType.cpp
// FUNCTION: 0x006095C0
void* GUI::GoToLevelUpMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x006095F0_GUI_GoToLevelUpMessage_Clone.cpp
// FUNCTION: 0x006095F0
void* GUI::GoToLevelUpMessage::Clone()
{
    return new GoToLevelUpMessage(*this);
}

// From src/GUI/0x00609660_GUI_GoToLevelUpMessage_InitType.cpp
// FUNCTION: 0x00609660
void GUI::GoToLevelUpMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609680_GUI_GoToLevelUpMessage_Read.cpp
// FUNCTION: 0x00609680
void GUI::GoToLevelUpMessage::Read(void* ar)
{
    ((Archive*)ar)->Slot8(&this->unk4);
    ((Archive*)ar)->Slot13(&this->unk8);
}

// From src/GUI/0x006096B0_GUI_GoToLevelUpMessage_GetName.cpp
// FUNCTION: 0x006096B0
void* GUI::GoToLevelUpMessage::GetName()
{
    static std::wstring s_name(L"GoToLevelUpMessage");
    return &s_name;
}

