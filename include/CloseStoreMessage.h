#pragma once
#include "Messages/Message.h"
#include <new>
namespace Messages { struct ClassInfo; }
class CloseStoreMessage : public Messages::Message
{
  public:
    CloseStoreMessage()
    {
    }
    CloseStoreMessage(const CloseStoreMessage &other) : Messages::Message(other)
    {
    }
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
