#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
class ExitPartyPickerMessage : public Messages::GameMessage
{
  public:
    ExitPartyPickerMessage()
    {
    }
    ExitPartyPickerMessage(const ExitPartyPickerMessage &other) : Messages::GameMessage(other)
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
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::GameMessage::StaticClassInfo())
    static Messages::Message *Create();
};
