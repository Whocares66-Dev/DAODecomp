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
    struct GetType
    {
        static int s_guard;
    };
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    static Messages::Message *Create();
    float yawDelta;
    float pitchDelta;
};
