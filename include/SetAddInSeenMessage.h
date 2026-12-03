#pragma once
#include "Messages/Message.h"
using Messages::ClassInfo;

class SetAddInSeenMessage : public Messages::Message
{
  public:
    struct GetType
    {
        static unsigned int s_guard;
    };
    virtual void *GetType();         // override slot 0, matched, 0x004B27F0
    virtual void *Clone();           // override slot 1, matched, 0x004B3A30
    virtual void InitType();         // override slot 2, matched, 0x004B2820
    virtual void Read(void *stream); // override slot 5, matched, 0x007749C0
    virtual void *GetName();         // new slot 6, matched, 0x004B3AA0
    static ClassInfo s_classInfo;
    SetAddInSeenMessage() : Messages::Message()
    {
        addInIndex = 0;
    }
    SetAddInSeenMessage(const SetAddInSeenMessage &other) : Messages::Message(other)
    {
        addInIndex = other.addInIndex;
    }
    static void *Create();
    int addInIndex; // +0x4 own, 3 files
};
