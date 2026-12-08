#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class BeginAccountCreationFlowMessage : public Messages::Message
{
  public:
    BeginAccountCreationFlowMessage() : Messages::Message()
    {
    }
    BeginAccountCreationFlowMessage(const BeginAccountCreationFlowMessage &other) : Messages::Message(other)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream)
    {
    }
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
