#pragma once
#include "Messages/Message.h"

class DoCancelLoginMessage : public Messages::Message
{
  public:
    static void *__cdecl Create();
    DoCancelLoginMessage() : Messages::Message()
    {
    }
    DoCancelLoginMessage(const DoCancelLoginMessage &other) : Messages::Message(other)
    {
    }
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
