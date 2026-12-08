#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class CountIngredientsMessage : public Messages::Message
{
  public:
    CountIngredientsMessage()
    {
    }
    CountIngredientsMessage(const CountIngredientsMessage &other) : Messages::Message(other)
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
