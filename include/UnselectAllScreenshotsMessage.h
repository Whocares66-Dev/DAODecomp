#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class UnselectAllScreenshotsMessage : public Messages::Message
{
  public:
    UnselectAllScreenshotsMessage()
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
