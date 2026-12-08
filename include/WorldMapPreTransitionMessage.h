#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class WorldMapPreTransitionMessage : public Messages::GameMessage
{
  public:
    WorldMapPreTransitionMessage()
    {
    }
    WorldMapPreTransitionMessage(const WorldMapPreTransitionMessage &other) : Messages::GameMessage(other)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    static Messages::Message *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
