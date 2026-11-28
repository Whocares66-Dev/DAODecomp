#pragma once
#include "Messages/GameMessage.h"
class RefreshCreditEntriesMessage : public Messages::GameMessage
{
  public:
    RefreshCreditEntriesMessage()
    {
    }
    RefreshCreditEntriesMessage(const RefreshCreditEntriesMessage &other) : Messages::GameMessage(other)
    {
    }
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
