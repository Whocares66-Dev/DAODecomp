#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class ConfirmPurchaseMessage : public Messages::Message
{
  public:
    ConfirmPurchaseMessage()
    {
    }
    ConfirmPurchaseMessage(const ConfirmPurchaseMessage &other) : Messages::Message(other)
    {
    }
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    static ConfirmPurchaseMessage *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
