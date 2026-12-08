#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
class UnselectPartyMemberMessage : public Messages::GameMessage
{
  public:
    UnselectPartyMemberMessage()
    {
        slot = 0;
    }
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::GameMessage::StaticClassInfo())
    unsigned char slot;
    static Messages::Message *Create();
};
