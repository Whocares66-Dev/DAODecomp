#include "RotatePaperdollLeftMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo RotatePaperdollLeftMessage::s_classInfo = {-1, 0};
unsigned int RotatePaperdollLeftMessage::GetType::s_guard;

namespace Messages
{
extern int s_classInfo[1];
}

struct ClassInfoStub
{
    void *parent;
};

extern unsigned int DAT_00C331B0;

extern ClassInfoStub DAT_00BFB1E0;

extern ClassInfoStub DAT_00BF0C2C;

// From src/Messaging/0x00605C40_RotatePaperdollLeftMessage_GetType.cpp
// FUNCTION: 0x00605C40
void *RotatePaperdollLeftMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00605C70_RotatePaperdollLeftMessage_InitType.cpp
// FUNCTION: 0x00605C70
void RotatePaperdollLeftMessage::InitType()
{
    if ((DAT_00C331B0 & 1) == 0)
    {
        DAT_00C331B0 = DAT_00C331B0 | 1;
        DAT_00BFB1E0.parent = &DAT_00BF0C2C;
    }
}

// From src/Messaging/0x00607A20_RotatePaperdollLeftMessage_Create.cpp
// FUNCTION: 0x00607A20
void *RotatePaperdollLeftMessage::Create()
{
    return new RotatePaperdollLeftMessage();
}

// From src/Messaging/0x0060A300_RotatePaperdollLeftMessage_Clone.cpp
// FUNCTION: 0x0060A300
void *RotatePaperdollLeftMessage::Clone()
{
    return new RotatePaperdollLeftMessage(*this);
}

// From src/Messaging/0x0060A370_RotatePaperdollLeftMessage_GetName.cpp
// FUNCTION: 0x0060A370
void *RotatePaperdollLeftMessage::GetName()
{
    static ECBase::ECString s_name(L"RotatePaperdollLeftMessage");
    return &s_name;
}
