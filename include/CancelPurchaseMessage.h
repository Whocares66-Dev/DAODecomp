#pragma once
#include "Messages/Message.h"

class CancelPurchaseMessage : public Messages::Message
{
  public:
    CancelPurchaseMessage()
    {
    }
    CancelPurchaseMessage(const CancelPurchaseMessage &other) : Messages::Message(other)
    {
    }
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
