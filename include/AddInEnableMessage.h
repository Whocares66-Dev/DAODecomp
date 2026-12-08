#pragma once
#include "Messages/Message.h"
#include <new>
namespace Messages { struct ClassInfo; }
class AddInEnableMessage : public Messages::Message
{
  public:
    AddInEnableMessage() : Messages::Message()
    {
        contentIndex = 0;
    }
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    AddInEnableMessage(const AddInEnableMessage &other) : Messages::Message(other)
    {
        contentIndex = other.contentIndex;
    }
    unsigned int contentIndex;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
