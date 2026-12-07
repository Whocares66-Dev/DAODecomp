#pragma once
#include "Messages/Message.h"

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
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static ConfirmPurchaseMessage *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
