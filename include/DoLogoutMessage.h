#pragma once
#include "Messages/Message.h"

class DoLogoutMessage : public Messages::Message
{
  public:
    DoLogoutMessage()
    {
    }
    DoLogoutMessage(const DoLogoutMessage &other) : Messages::Message(other)
    {
    }
    static void *Create();
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream)
    {
    }
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
