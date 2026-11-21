#include "../../include/SelectPartyMemberIndexMessage.h"

extern unsigned int DAT_00C1D264;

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
    virtual void Slot8();
    virtual void Slot9();
    virtual void Serialize(void* p);
    virtual void Slot11();
    virtual void Slot12();
    virtual void Serialize2(void* p);
};

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x0070AA00_SelectPartyMemberIndexMessage_GetType.cpp
// FUNCTION: 0x0070AA00
void* SelectPartyMemberIndexMessage::GetType()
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

// From src/Messaging/0x0070AA40_SelectPartyMemberIndexMessage_InitType.cpp
// FUNCTION: 0x0070AA40
void* SelectPartyMemberIndexMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x0070AAA0_SelectPartyMemberIndexMessage_Read.cpp
// FUNCTION: 0x0070AAA0
void SelectPartyMemberIndexMessage::Read(void* stream)
{
    ((Archive*)stream)->Serialize(&this->unk4);
    ((Archive*)stream)->Serialize2(&this->unk6);
}

// From src/Messaging/0x0070BC90_SelectPartyMemberIndexMessage_Clone.cpp
// FUNCTION: 0x0070BC90
void * SelectPartyMemberIndexMessage::Clone()
{
    return new SelectPartyMemberIndexMessage(*this);
}

// From src/Messaging/0x0070BD00_SelectPartyMemberIndexMessage_GetName.cpp
// FUNCTION: 0x0070BD00
void* SelectPartyMemberIndexMessage::GetName()
{
    static std::wstring s_name(L"SelectPartyMemberIndexMessage");
    return &s_name;
}

// From src/Messaging/0x00776390_SelectPartyMemberIndexMessage_Create.cpp
// FUNCTION: 0x00776390
void* SelectPartyMemberIndexMessage::Create()
{
    SelectPartyMemberIndexMessage* p = new SelectPartyMemberIndexMessage();
    if (p) {
        p->unk4 = 0;
        p->unk6 = 0;
    }
    return p;
}
