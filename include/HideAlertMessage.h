#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class HideAlertMessage : public Messages::Message
{
  public:
    HideAlertMessage() : alertType(0)
    {
    }
    HideAlertMessage(const HideAlertMessage &other) : Messages::Message(other)
    {
        alertType = other.alertType;
    }
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    int alertType;
};
