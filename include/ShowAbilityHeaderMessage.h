#pragma once
#include "Messages/GameMessage.h"
#include <new>
class ShowAbilityHeaderMessage : public Messages::GameMessage
{
  public:
    ShowAbilityHeaderMessage()
    {
        abilityHeaderId = 0;
        abilityType = 0;
    }
    ShowAbilityHeaderMessage(const ShowAbilityHeaderMessage &other) : Messages::GameMessage(other)
    {
        abilityHeaderId = other.abilityHeaderId;
        abilityType = other.abilityType;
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
    short abilityHeaderId;
    unsigned char abilityType;
};
