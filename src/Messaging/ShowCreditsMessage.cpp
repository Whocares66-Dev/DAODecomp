#include "ShowCreditsMessage.h"
#include "Messages/DataStream.h"
#include "ECBase/ECString.h"

Messages::ClassInfo ShowCreditsMessage::s_classInfo = {-1, 0};
unsigned int ShowCreditsMessage::GetType::s_guard;

// From src/Messaging/0x007787F0_ShowCreditsMessage_Create.cpp
// FUNCTION: 0x007787F0
void *ShowCreditsMessage::Create(void)
{
    return new ShowCreditsMessage();
}

// From src/Messaging/0x0077E340_ShowCreditsMessage_Clone.cpp
// FUNCTION: 0x0077E340
void *ShowCreditsMessage::Clone()
{
    return new ShowCreditsMessage(*this);
}

// From src/Messaging/0x0077E3B0_ShowCreditsMessage_GetName.cpp
// FUNCTION: 0x0077E3B0
void *ShowCreditsMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowCreditsMessage");
    return &s_name;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void ShowCreditsMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowCreditsMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void ShowCreditsMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void ShowCreditsMessage::vf20(int,int,int,int)
{}

// Read: the exe folds this body with Messages::Message::Read_* (0x007749C0)
void ShowCreditsMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadUInt32(&creditsFileIndex);
}
