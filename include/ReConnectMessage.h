#pragma once
#include "Messages/Message.h"
using Messages::ClassInfo;

class ReConnectMessage : public Messages::Message
{
  public:
    virtual Messages::ClassInfo *GetType() const; // override slot 0, matched, 0x004744B0
    virtual Messages::Message *Clone();   // override slot 1, matched, 0x00475980
    virtual void InitType(); // override slot 2, matched, 0x004744E0
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual ECBase::ECString *GetName(); // new slot 6, matched, 0x004759F0
    static Messages::Message *Create();
    static ClassInfo s_classInfo;
    ReConnectMessage() : Messages::Message()
    {
    }
    ReConnectMessage(const ReConnectMessage &other) : Messages::Message(other)
    {
    }
    struct GetType
    {
        static unsigned int s_guard;
    };
};
