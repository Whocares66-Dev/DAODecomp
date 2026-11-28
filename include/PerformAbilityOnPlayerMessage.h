#pragma once
#include "Messages/GameMessage.h"
class PerformAbilityOnPlayerMessage : public Messages::GameMessage
{
  public:
    PerformAbilityOnPlayerMessage()
    {
        field4 = 0;
    }
    PerformAbilityOnPlayerMessage(const PerformAbilityOnPlayerMessage &other) : Messages::GameMessage(other)
    {
        field4 = other.field4;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int field4;
};
