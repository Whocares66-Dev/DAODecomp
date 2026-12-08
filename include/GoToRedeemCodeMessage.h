#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class GoToRedeemCodeMessage : public Messages::Message
{
  public:
    GoToRedeemCodeMessage()
    {
    }
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual ECBase::ECString *GetName();
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
