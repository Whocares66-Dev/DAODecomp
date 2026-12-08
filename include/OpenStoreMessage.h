#pragma once
#include "Messages/GameMessage.h"
#include <new>
namespace Messages { struct ClassInfo; }

class OpenStoreMessage : public Messages::Message
{
  public:
    virtual Messages::ClassInfo *GetType() const; // override slot 0, matched, 0x0064DCF0
    virtual Messages::Message *Clone();   // override slot 1, matched, 0x00652780
    virtual void InitType(); // override slot 2, matched, 0x0064DD20
    virtual ECBase::ECString *GetName(); // new slot 6, matched, 0x006527F0
    static Messages::ClassInfo s_classInfo;
    OpenStoreMessage()
    {
    }
    OpenStoreMessage(const OpenStoreMessage &other) : Messages::Message(other)
    {
    }
    struct GetType
    {
        static unsigned int s_guard;
    };
};
