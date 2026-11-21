#include "../../include/UpdateHeroAppearanceMessage.h"

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C369B0;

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

// From src/Messaging/0x007343E0_UpdateHeroAppearanceMessage_GetType.cpp
// FUNCTION: 0x007343E0
void* UpdateHeroAppearanceMessage::GetType()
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

// From src/Messaging/0x007734F0_UpdateHeroAppearanceMessage_InitType.cpp
// FUNCTION: 0x007734F0
void* UpdateHeroAppearanceMessage::InitType()
{
    if ((DAT_00C369B0 & 1) == 0) {
        DAT_00C369B0 = DAT_00C369B0 | 1;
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

// From src/Messaging/0x00773550_UpdateHeroAppearanceMessage_Read.cpp
// FUNCTION: 0x00773550
void UpdateHeroAppearanceMessage::Read(void* stream)
{
    ((Archive*)stream)->Slot9(&this->unk4);
    ((Archive*)stream)->Slot8(&this->unk8);
    ((Archive*)stream)->Slot8(&this->unkC);
}

// From src/Messaging/0x00777FC0_UpdateHeroAppearanceMessage_Create.cpp
// FUNCTION: 0x00777FC0
void * UpdateHeroAppearanceMessage::Create()
{
    return new UpdateHeroAppearanceMessage();
}

// From src/Messaging/0x0077C640_UpdateHeroAppearanceMessage_Clone.cpp
// FUNCTION: 0x0077C640
void * UpdateHeroAppearanceMessage::Clone()
{
    return new UpdateHeroAppearanceMessage(*this);
}

// From src/Messaging/0x0077C6C0_UpdateHeroAppearanceMessage_GetName.cpp
// FUNCTION: 0x0077C6C0
void * UpdateHeroAppearanceMessage::GetName()
{
    static std::wstring s_name(L"UpdateHeroAppearanceMessage");
    return &s_name;
}
