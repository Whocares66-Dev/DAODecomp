#pragma once
#include "Messages/Message.h"
class RotatePaperdollLeftMessage : public Messages::Message
{
  public:
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    RotatePaperdollLeftMessage() : angle(0)
    {
    }
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static void *Create();
    float angle;
};
