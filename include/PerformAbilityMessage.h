#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class PerformAbilityMessage : public Messages::GameMessage
{
  public:
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    PerformAbilityMessage() : abilityId(0), creatureId(0), itemId(0)
    {
    }
    static Messages::Message *Create();
    unsigned int abilityId;
    unsigned int creatureId;
    unsigned int itemId;
};
