#include "../../include/FindAbilityChainsMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C36278;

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
    virtual void Slot9(void* p);
};

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00717C00_FindAbilityChainsMessage_GetType.cpp
// FUNCTION: 0x00717C00
void* FindAbilityChainsMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00717C40_FindAbilityChainsMessage_InitType.cpp
// FUNCTION: 0x00717C40
void* FindAbilityChainsMessage::InitType()
{
    if ((DAT_00C36278 & 1) == 0) {
        DAT_00C36278 = DAT_00C36278 | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((int)s_classInfo.name == -1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x00717CA0_FindAbilityChainsMessage_Read.cpp
// FUNCTION: 0x00717CA0
void FindAbilityChainsMessage::Read(void* stream)
{
    Archive* ar = (Archive*)stream;
    ar->Slot8(&this->FindAbilityChainsMessage_data);
    ar->Slot9(&this->unk8);
    ar->Slot8(&this->unkC);
}

// From src/Messaging/0x00717CE0_FindAbilityChainsMessage_Create.cpp
// FUNCTION: 0x00717CE0
void* FindAbilityChainsMessage::Create()
{
    return new FindAbilityChainsMessage();
}

// From src/Messaging/0x00718400_FindAbilityChainsMessage_Clone.cpp
// FUNCTION: 0x00718400
void* FindAbilityChainsMessage::Clone()
{
    return new FindAbilityChainsMessage(*this);
}

// From src/Messaging/0x00718480_FindAbilityChainsMessage_GetName.cpp
// FUNCTION: 0x00718480
void* FindAbilityChainsMessage::GetName()
{
    static std::wstring s_name(L"FindAbilityChainsMessage");
    return &s_name;
}
