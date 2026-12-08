#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class UpdateGameMessage : public Messages::Message
{
  public:
    UpdateGameMessage()
    {
    }
    static Messages::Message *Create();
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
