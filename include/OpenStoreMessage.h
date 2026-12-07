#pragma once
#include "Messages/GameMessage.h"
#include <new>

class OpenStoreMessage : public Messages::Message
{
  public:
    virtual void *GetType() const; // override slot 0, matched, 0x0064DCF0
    virtual void *Clone();   // override slot 1, matched, 0x00652780
    virtual void InitType(); // override slot 2, matched, 0x0064DD20
    virtual void *GetName(); // new slot 6, matched, 0x006527F0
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
