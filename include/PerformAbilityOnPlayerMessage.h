#pragma once
#include "Messages/GameMessage.h"
class PerformAbilityOnPlayerMessage : public Messages::GameMessage
{
  public:
    PerformAbilityOnPlayerMessage()
    {
        playerId = 0;
    }
    PerformAbilityOnPlayerMessage(const PerformAbilityOnPlayerMessage &other) : Messages::GameMessage(other)
    {
        playerId = other.playerId;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int playerId;
};
