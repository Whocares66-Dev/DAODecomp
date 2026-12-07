#pragma once
#include "Messages/Message.h"
#include <new>
class AddInEnableMessage : public Messages::Message
{
  public:
    AddInEnableMessage() : Messages::Message()
    {
        contentIndex = 0;
    }
    static void *Create();
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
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
