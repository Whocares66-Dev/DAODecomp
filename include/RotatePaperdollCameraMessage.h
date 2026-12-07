#pragma once
#include "Messages/Message.h"

class RotatePaperdollCameraMessage : public Messages::Message
{
  public:
    RotatePaperdollCameraMessage() : yawDelta(0.0f), pitchDelta(0.0f)
    {
    }
    virtual void *GetName();
    virtual void *GetType() const;
    struct GetType
    {
        static int s_guard;
    };
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    float yawDelta;
    float pitchDelta;
};
