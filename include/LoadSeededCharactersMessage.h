#pragma once
#include "Messages/Message.h"
namespace Messages
{
struct ClassInfo;
}

class LoadSeededCharactersMessage : public Messages::Message
{
  public:
    LoadSeededCharactersMessage()
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream)
    {
    }
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
