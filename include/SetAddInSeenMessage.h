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
    virtual Messages::ClassInfo *GetType() const;         // override slot 0, matched, 0x004B27F0
    virtual Messages::Message *Clone();           // override slot 1, matched, 0x004B3A30
    virtual void InitType();         // override slot 2, matched, 0x004B2820
    virtual void Read(Messages::DataStream *stream); // override slot 5, matched, 0x007749C0
    virtual ECBase::ECString *GetName();         // new slot 6, matched, 0x004B3AA0
    static ClassInfo s_classInfo;
    SetAddInSeenMessage() : Messages::Message()
    {
        addInIndex = 0;
    }
    static Messages::Message *Create();
    unsigned int addInIndex; // +0x4
};
