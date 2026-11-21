#include "../../include/RotatePaperdollRightMessage.h"

namespace Messages {
extern int s_classInfo[1];
}

struct ClassInfoStub {
    void *parent;

};

extern unsigned int DAT_00C331B4;

extern ClassInfoStub DAT_00BFB214;

extern ClassInfoStub DAT_00BF0C2C;

extern ClassInfoStub DAT_00BFB210;

namespace std {
struct wstring {
    wstring(const wchar_t *s);
    ~wstring();
};
}

// From src/Messaging/0x00605C90_RotatePaperdollRightMessage_GetType.cpp
// FUNCTION: 0x00605C90
void * RotatePaperdollRightMessage::GetType()
{
    if ((DAT_00C331B4 & 1) == 0) {
        DAT_00C331B4 = DAT_00C331B4 | 1;
        DAT_00BFB214.parent = &DAT_00BF0C2C;
    }
    return &DAT_00BFB210;
}

// From src/Messaging/0x00605CC0_RotatePaperdollRightMessage_InitType.cpp
// FUNCTION: 0x00605CC0
void * RotatePaperdollRightMessage::InitType()
{
    if ((DAT_00C331B4 & 1) == 0) {
        DAT_00C331B4 = DAT_00C331B4 | 1;
        DAT_00BFB214.parent = &DAT_00BF0C2C;
    }
    return (void *)0x1;
}

// From src/Messaging/0x00607A90_RotatePaperdollRightMessage_Create.cpp
// FUNCTION: 0x00607A90
void * RotatePaperdollRightMessage::Create()
{
    return new RotatePaperdollRightMessage();
}

// From src/Messaging/0x0060A3E0_RotatePaperdollRightMessage_Clone.cpp
// FUNCTION: 0x0060A3E0
void * RotatePaperdollRightMessage::Clone()
{
    return new RotatePaperdollRightMessage(*this);
}

// From src/Messaging/0x0060A450_RotatePaperdollRightMessage_GetName.cpp
// FUNCTION: 0x0060A450
void * RotatePaperdollRightMessage::GetName()
{
    static std::wstring s_name(L"RotatePaperdollRightMessage");
    return &s_name;
}
