#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class LoadModuleSkipUnauthorizedMessage : public Messages::Message
{
  public:
    LoadModuleSkipUnauthorizedMessage() : Messages::Message()
    {
    }
    LoadModuleSkipUnauthorizedMessage(const LoadModuleSkipUnauthorizedMessage &other) : Messages::Message(other)
    {
    }
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    static Messages::Message *Create();
};
