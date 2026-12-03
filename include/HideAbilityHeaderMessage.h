#pragma once
#include "Messages/GameMessage.h"
class HideAbilityHeaderMessage : public Messages::GameMessage
{
  public:
    HideAbilityHeaderMessage() : Messages::GameMessage()
    {
        abilityHeaderId = 0;
        abilityType = 0;
    }
    HideAbilityHeaderMessage(const HideAbilityHeaderMessage &other) : Messages::GameMessage(other)
    {
        abilityHeaderId = other.abilityHeaderId;
        abilityType = other.abilityType;
    }
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static void *Create();
    unsigned short abilityHeaderId;
    unsigned char abilityType;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
