#pragma once
#include "Messages/Message.h"

class BeginAccountCreationFlowMessage : public Messages::Message
{
  public:
    BeginAccountCreationFlowMessage() : Messages::Message()
    {
    }
    BeginAccountCreationFlowMessage(const BeginAccountCreationFlowMessage &other) : Messages::Message(other)
    {
    }
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream)
    {
    }
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
