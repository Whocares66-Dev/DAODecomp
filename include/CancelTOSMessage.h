#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class CancelTOSMessage : public Messages::Message
{
  public:
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual ECBase::ECString *GetName();
    CancelTOSMessage()
    {
    }
    CancelTOSMessage(const CancelTOSMessage &other) : Messages::Message(other)
    {
    }
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
