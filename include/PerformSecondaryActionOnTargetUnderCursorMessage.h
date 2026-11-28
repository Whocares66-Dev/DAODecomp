#pragma once
#include "Messages/GameMessage.h"
class PerformSecondaryActionOnTargetUnderCursorMessage : public Messages::GameMessage
{
  public:
    PerformSecondaryActionOnTargetUnderCursorMessage()
    {
    }
    PerformSecondaryActionOnTargetUnderCursorMessage(const PerformSecondaryActionOnTargetUnderCursorMessage &other)
        : Messages::GameMessage(other)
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
    static Messages::Message *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
