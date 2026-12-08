#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class DoLogoutMessage : public Messages::Message
{
  public:
    DoLogoutMessage()
    {
    }
    DoLogoutMessage(const DoLogoutMessage &other) : Messages::Message(other)
    {
    }
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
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
