#pragma once
#include "Messages/Message.h"
class AddInDisableMessage : public Messages::Message
{
  public:
    AddInDisableMessage()
    {
        unk4 = 0;
    }
    AddInDisableMessage(const AddInDisableMessage &other) : Messages::Message(other)
    {
        unk4 = other.unk4;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int unk4;
};
