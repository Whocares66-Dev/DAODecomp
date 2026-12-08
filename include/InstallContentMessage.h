#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class InstallContentMessage : public Messages::Message
{
  public:
    InstallContentMessage()
    {
        flag4 = 0;
    }
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    bool flag4;
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
