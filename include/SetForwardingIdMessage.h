#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
class SetForwardingIdMessage : public Messages::Message
{
  public:
    SetForwardingIdMessage();
    SetForwardingIdMessage(const SetForwardingIdMessage &other);
    virtual ~SetForwardingIdMessage()
    {
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    ECBase::ECString name;
};
