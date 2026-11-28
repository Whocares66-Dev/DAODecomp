#pragma once
#include "Messages/Message.h"

class InstallContentMessage : public Messages::Message
{
  public:
    InstallContentMessage()
    {
        flag4 = 0;
    }
    __forceinline InstallContentMessage(const InstallContentMessage &other) : Messages::Message(other)
    {
        flag4 = other.flag4;
    }
    static void *Create();
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    unsigned char flag4;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
