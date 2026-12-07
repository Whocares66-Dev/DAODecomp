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
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
