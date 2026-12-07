#pragma once
#include "Messages/Message.h"
using Messages::ClassInfo;

class SetOfferSeenMessage : public Messages::Message
{
  public:
    struct GetType
    {
        static unsigned int s_guard;
    };
    SetOfferSeenMessage() : offerIndex(0)
    {
    }
    static ClassInfo s_classInfo;
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static void *Create();
    unsigned int offerIndex;
};
