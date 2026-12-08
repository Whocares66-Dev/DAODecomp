#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
class CharGenAssignAbilityMessage : public Messages::GameMessage
{
  public:
    CharGenAssignAbilityMessage()
    {
        creatureId = 0;
        abilityId = 0;
        abilityType = 0;
    }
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
    static Messages::Message *Create();
    unsigned int creatureId;
    int abilityId; // A negative ID removes the ability.
    int abilityType;
};
