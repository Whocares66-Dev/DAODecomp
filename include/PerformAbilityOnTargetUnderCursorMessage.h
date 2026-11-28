#pragma once
#include "Messages/GameMessage.h"
class PerformAbilityOnTargetUnderCursorMessage : public Messages::GameMessage
{
  public:
    PerformAbilityOnTargetUnderCursorMessage()
    {
    }
    PerformAbilityOnTargetUnderCursorMessage(const PerformAbilityOnTargetUnderCursorMessage &other)
        : Messages::GameMessage(other)
    {
    }
    virtual void Read(void *stream)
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
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
