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
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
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
