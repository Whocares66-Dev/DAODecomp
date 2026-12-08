#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class RotatePaperdollCameraMessage : public Messages::Message
{
  public:
    RotatePaperdollCameraMessage() : yawDelta(0.0f), pitchDelta(0.0f)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    static Messages::Message *Create();
    float yawDelta;
    float pitchDelta;
};
