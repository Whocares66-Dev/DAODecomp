#pragma once
#include "Messages/Message.h"

class DoCreateAccountMessage : public Messages::Message
{
  public:
    DoCreateAccountMessage()
    {
    }
    DoCreateAccountMessage(const DoCreateAccountMessage &other) : Messages::Message(other)
    {
    }
    virtual void Read(Messages::DataStream *stream)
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
