#include "NextPageMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo NextPageMessage::s_classInfo = {-1, 0};
unsigned int NextPageMessage::GetType::s_guard;

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C35254;

// From src/Messaging/0x00771A40_NextPageMessage_GetType.cpp
// FUNCTION: 0x00771A40
void *NextPageMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0)
        {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00771A80_NextPageMessage_InitType.cpp
// FUNCTION: 0x00771A80
void NextPageMessage::InitType()
{
    if ((DAT_00C35254 & 1) == 0)
    {
        DAT_00C35254 = DAT_00C35254 | 1;
        if ((DAT_00C1D264 & 1) == 0)
        {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (DAT_00C1D264 & 1) == 0)
    {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x007793B0_NextPageMessage_Create.cpp
// FUNCTION: 0x007793B0
Messages::Message *NextPageMessage::Create()
{
    return new NextPageMessage();
}

// From src/Messaging/0x0077A170_NextPageMessage_Clone.cpp
// FUNCTION: 0x0077A170
void *NextPageMessage::Clone()
{
    return new NextPageMessage(*this);
}

// From src/Messaging/0x0077A1E0_NextPageMessage_GetName.cpp
// FUNCTION: 0x0077A1E0
void *NextPageMessage::GetName()
{
    static ECBase::ECString s_name(L"NextPageMessage");
    return &s_name;
}
