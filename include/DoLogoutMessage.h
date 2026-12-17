#pragma once
#include "Messages/Message.h"
namespace Messages
{
struct ClassInfo;
}

class DoLogoutMessage : public Messages::Message
{
  public:
    DoLogoutMessage()
    {
    }
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream)
    {
    }
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
