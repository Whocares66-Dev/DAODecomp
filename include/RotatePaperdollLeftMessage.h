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
    RotatePaperdollLeftMessage(const RotatePaperdollLeftMessage &other) : Messages::Message(other), angle(other.angle)
    {
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static void *Create();
    float angle;
};
