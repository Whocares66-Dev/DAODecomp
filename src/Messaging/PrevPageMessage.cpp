#include "PrevPageMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo PrevPageMessage::s_classInfo = {-1, 0};
unsigned int PrevPageMessage::GetType::s_guard;

extern unsigned int DAT_00C1D264;

extern unsigned int DAT_00C35258;

// From src/Messaging/0x00771AE0_PrevPageMessage_GetType.cpp
// FUNCTION: 0x00771AE0
void *PrevPageMessage::GetType()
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

// From src/Messaging/0x00771B20_PrevPageMessage_InitType.cpp
// FUNCTION: 0x00771B20
void PrevPageMessage::InitType()
{
    if ((DAT_00C35258 & 1) == 0)
    {
        DAT_00C35258 = DAT_00C35258 | 1;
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

// From src/Messaging/0x00779410_PrevPageMessage_Create.cpp
// FUNCTION: 0x00779410
void *PrevPageMessage::Create()
{
    return new PrevPageMessage();
}

// From src/Messaging/0x0077A250_PrevPageMessage_Clone.cpp
// FUNCTION: 0x0077A250
void *PrevPageMessage::Clone()
{
    return new PrevPageMessage(*this);
}

// From src/Messaging/0x0077A2C0_PrevPageMessage_GetName.cpp
// FUNCTION: 0x0077A2C0
void *PrevPageMessage::GetName()
{
    static ECBase::ECString s_name(L"PrevPageMessage");
    return &s_name;
}
