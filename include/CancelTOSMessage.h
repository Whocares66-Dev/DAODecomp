#pragma once
#include "Messages/Message.h"

class CancelTOSMessage : public Messages::Message
{
  public:
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void *GetName();
    CancelTOSMessage()
    {
    }
    CancelTOSMessage(const CancelTOSMessage &other) : Messages::Message(other)
    {
    }
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
