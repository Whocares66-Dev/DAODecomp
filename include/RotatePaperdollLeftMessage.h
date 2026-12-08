#pragma once
#include "Messages/Message.h"
class RotatePaperdollLeftMessage : public Messages::Message
{
  public:
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    RotatePaperdollLeftMessage() : angle(0)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    float angle;
};
