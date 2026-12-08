#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class SelectPreviousCreatureTargetMessage : public Messages::GameMessage
{
  public:
    SelectPreviousCreatureTargetMessage()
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
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::GameMessage::StaticClassInfo())
};
