#include "UnselectPartyMemberMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UnselectPartyMemberMessage::s_classInfo = {-1, 0};
unsigned int UnselectPartyMemberMessage::GetType::s_guard;

extern unsigned int DAT_00C1D264;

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
