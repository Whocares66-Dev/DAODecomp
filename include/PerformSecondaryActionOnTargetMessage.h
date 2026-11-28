#pragma once
#include "Messages/GameMessage.h"

class PerformSecondaryActionOnTargetMessage : public Messages::GameMessage
{
  public:
    PerformSecondaryActionOnTargetMessage()
    {
    }
    PerformSecondaryActionOnTargetMessage(const PerformSecondaryActionOnTargetMessage &other)
        : Messages::GameMessage(other)
    {
    }
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
