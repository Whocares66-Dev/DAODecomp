#pragma once
#include "Messages/GameMessage.h"

class WorldMapPreTransitionMessage : public Messages::GameMessage
{
  public:
    WorldMapPreTransitionMessage()
    {
    }
    WorldMapPreTransitionMessage(const WorldMapPreTransitionMessage &other) : Messages::GameMessage(other)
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
