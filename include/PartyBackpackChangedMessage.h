#pragma once
#include "Messages/Message.h"

class PartyBackpackChangedMessage : public Messages::Message
{
  public:
    PartyBackpackChangedMessage()
    {
    }
    virtual void Read(void *stream)
    {
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create();
};
