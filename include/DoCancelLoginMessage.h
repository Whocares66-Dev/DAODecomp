#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class DoCancelLoginMessage : public Messages::Message
{
  public:
    static Messages::Message *__cdecl Create();
    DoCancelLoginMessage() : Messages::Message()
    {
    }
    DoCancelLoginMessage(const DoCancelLoginMessage &other) : Messages::Message(other)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
