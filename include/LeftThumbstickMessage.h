#pragma once
#include "Messages/GameMessage.h"

class LeftThumbstickMessage : public Messages::GameMessage
{
  public:
    LeftThumbstickMessage()
    {
    }
    LeftThumbstickMessage(const LeftThumbstickMessage &other) : Messages::GameMessage(other)
    {
    }
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::Message *Create();
};
