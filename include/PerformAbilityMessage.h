#pragma once
#include "Messages/GameMessage.h"

class PerformAbilityMessage : public Messages::GameMessage
{
  public:
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    PerformAbilityMessage() : abilityId(0), creatureId(0), itemId(0)
    {
    }
    static void *Create();
    unsigned int abilityId;
    unsigned int creatureId;
    unsigned int itemId;
};
