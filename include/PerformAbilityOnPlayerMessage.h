#pragma once
#include "Messages/GameMessage.h"
class PerformAbilityOnPlayerMessage : public Messages::GameMessage
{
  public:
    PerformAbilityOnPlayerMessage()
    {
        playerId = 0;
    }
    static void *Create();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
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
