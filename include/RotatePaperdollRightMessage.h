#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class RotatePaperdollRightMessage : public Messages::Message
{
  public:
    RotatePaperdollRightMessage() : Messages::Message()
    {
        angle = 0.0f;
    }
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    float angle;
};
