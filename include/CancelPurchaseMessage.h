#pragma once
#include "Messages/Message.h"
namespace Messages
{
struct ClassInfo;
}

class CancelPurchaseMessage : public Messages::Message
{
  public:
    CancelPurchaseMessage()
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
