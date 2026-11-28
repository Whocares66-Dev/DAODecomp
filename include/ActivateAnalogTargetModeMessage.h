#pragma once
#include "Messages/GameMessage.h"

class ActivateAnalogTargetModeMessage : public Messages::GameMessage
{
  public:
    ActivateAnalogTargetModeMessage()
    {
    }
    ActivateAnalogTargetModeMessage(const ActivateAnalogTargetModeMessage &other) : Messages::GameMessage(other)
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void *GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
