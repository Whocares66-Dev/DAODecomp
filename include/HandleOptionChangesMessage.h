#pragma once
#include "Messages/Message.h"

class HandleOptionChangesMessage : public Messages::Message
{
  public:
    HandleOptionChangesMessage()
    {
    }
    HandleOptionChangesMessage(const HandleOptionChangesMessage &other) : Messages::Message(other)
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
