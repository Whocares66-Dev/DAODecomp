#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class AddInDisableMessage : public Messages::Message
{
  public:
    AddInDisableMessage()
    {
        contentIndex = 0;
    }
    AddInDisableMessage(const AddInDisableMessage &other) : Messages::Message(other)
    {
        contentIndex = other.contentIndex;
    }
    static Messages::Message *Create();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int contentIndex;
};
