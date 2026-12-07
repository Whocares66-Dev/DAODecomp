#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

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
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
