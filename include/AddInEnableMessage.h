#pragma once
#include "Messages/Message.h"
#include <new>
class AddInEnableMessage : public Messages::Message
{
  public:
    AddInEnableMessage() : Messages::Message()
    {
        unk4 = 0;
    }
    static void *Create();
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    AddInEnableMessage(const AddInEnableMessage &other) : Messages::Message(other)
    {
        unk4 = other.unk4;
    }
    int unk4;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
