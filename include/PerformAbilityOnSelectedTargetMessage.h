#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class PerformAbilityOnSelectedTargetMessage : public Messages::GameMessage
{
  public:
    PerformAbilityOnSelectedTargetMessage()
    {
    }
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    static Messages::Message *Create();
    struct GetType
    {
        static int s_guard;
    };
};
