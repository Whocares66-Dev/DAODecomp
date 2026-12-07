#pragma once
#include "Messages/Message.h"

class RotatePaperdollRightMessage : public Messages::Message
{
  public:
    RotatePaperdollRightMessage() : Messages::Message()
    {
        angle = 0.0f;
    }
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual void *GetName();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    float angle;
};
