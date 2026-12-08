#pragma once
#include "Messages/Message.h"
using Messages::ClassInfo;

class SetOfferSeenMessage : public Messages::Message
{
  public:
    SetOfferSeenMessage() : offerIndex(0)
    {
    }
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    unsigned int offerIndex;
};
