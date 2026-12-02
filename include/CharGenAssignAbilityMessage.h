#pragma once
#include "Messages/GameMessage.h"
class CharGenAssignAbilityMessage : public Messages::GameMessage
{
  public:
    CharGenAssignAbilityMessage()
    {
        creatureId = 0;
        abilityId = 0;
        unkC = 0;
    }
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
    static void *Create();
    unsigned int creatureId;
    int abilityId; // A negative ID removes the ability.
    int unkC;
};
