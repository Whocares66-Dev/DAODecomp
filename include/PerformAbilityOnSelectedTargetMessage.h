#pragma once
#include "Messages/GameMessage.h"

class PerformAbilityOnSelectedTargetMessage : public Messages::GameMessage
{
  public:
    PerformAbilityOnSelectedTargetMessage()
    {
    }
    PerformAbilityOnSelectedTargetMessage(const PerformAbilityOnSelectedTargetMessage &other)
        : Messages::GameMessage(other)
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    static Messages::Message *Create();
    struct GetType
    {
        static int s_guard;
    };
};
