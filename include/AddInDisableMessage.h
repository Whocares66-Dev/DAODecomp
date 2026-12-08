#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class AddInDisableMessage : public Messages::Message
{
  public:
    AddInDisableMessage()
    {
        contentIndex = 0;
    }
    AddInDisableMessage(const AddInDisableMessage &other) : Messages::Message(other)
    {
        contentIndex = other.contentIndex;
    }
    static Messages::Message *Create();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    unsigned int contentIndex;
};
