#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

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
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
