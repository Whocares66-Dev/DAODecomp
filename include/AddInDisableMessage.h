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
    static void *Create();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual void *GetName();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int contentIndex;
};
