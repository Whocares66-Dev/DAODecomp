#pragma once
#include "Messages/Message.h"
class SetBackpackSortMessage : public Messages::Message
{
  public:
    SetBackpackSortMessage() : Messages::Message()
    {
        unk4 = 0;
    }
    SetBackpackSortMessage(const SetBackpackSortMessage &other) : Messages::Message(other)
    {
        unk4 = other.unk4;
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int unk4;
};
