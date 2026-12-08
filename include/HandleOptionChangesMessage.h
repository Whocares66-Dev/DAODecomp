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
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
