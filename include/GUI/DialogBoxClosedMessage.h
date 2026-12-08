#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

namespace GUI
{
class DialogBoxClosedMessage : public Messages::Message
{
  public:
    DialogBoxClosedMessage(const DialogBoxClosedMessage &other) : Messages::Message(other)
    {
    }
    DialogBoxClosedMessage() : Messages::Message()
    {
    }
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
} // namespace GUI
