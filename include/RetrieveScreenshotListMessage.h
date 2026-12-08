#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class RetrieveScreenshotListMessage : public Messages::Message
{
  public:
    RetrieveScreenshotListMessage()
    {
    }
    RetrieveScreenshotListMessage(const RetrieveScreenshotListMessage &other) : Messages::Message(other)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
