#pragma once
#include <new>
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class GUICanDeleteSSMessage : public Messages::Message
{
  public:
    GUICanDeleteSSMessage() : Messages::Message()
    {
        flag4 = 0;
    }
    GUICanDeleteSSMessage(const GUICanDeleteSSMessage &other) : Messages::Message(other)
    {
        flag4 = other.flag4;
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
