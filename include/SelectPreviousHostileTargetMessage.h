#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
class SelectPreviousHostileTargetMessage : public Messages::GameMessage
{
  public:
    SelectPreviousHostileTargetMessage()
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
    static Messages::GameMessage *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
