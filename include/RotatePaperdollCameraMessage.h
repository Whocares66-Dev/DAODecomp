#pragma once
#include "Messages/Message.h"

class RotatePaperdollCameraMessage : public Messages::Message
{
  public:
    RotatePaperdollCameraMessage() : unk4(0.0f), unk8(0.0f)
    {
    }
    virtual void *GetName();
    virtual void *GetType();
    struct GetType
    {
        static int s_guard;
    };
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    float unk4;
    float unk8;
};
