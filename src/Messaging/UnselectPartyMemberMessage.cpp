#include "UnselectPartyMemberMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UnselectPartyMemberMessage::s_classInfo = {-1, 0};
unsigned int UnselectPartyMemberMessage::GetType::s_guard;

class MessageStream
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void ReadField(void *field);
};

// From src/Messaging/0x00779830_UnselectPartyMemberMessage_Create.cpp
// FUNCTION: 0x00779830
void *UnselectPartyMemberMessage::Create()
{
    return new UnselectPartyMemberMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UnselectPartyMemberMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UnselectPartyMemberMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UnselectPartyMemberMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void UnselectPartyMemberMessage::vf20(int,int,int,int)
{}
