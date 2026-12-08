#pragma once
#include "Messages/GameMessage.h"
#include <new>
namespace Messages { struct ClassInfo; }
class ShowAbilityHeaderMessage : public Messages::GameMessage
{
  public:
    ShowAbilityHeaderMessage()
    {
        abilityHeaderId = 0;
        abilityType = 0;
    }
    static Messages::Message *Create();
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
    short abilityHeaderId;
    unsigned char abilityType;
};
