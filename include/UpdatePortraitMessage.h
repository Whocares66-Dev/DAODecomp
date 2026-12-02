#pragma once
#include "Messages/Message.h"
#include <new>
class UpdatePortraitMessage : public Messages::Message
{
  public:
    UpdatePortraitMessage()
    {
    }
    UpdatePortraitMessage(const UpdatePortraitMessage &other) : Messages::Message(other)
    {
    }
    static void *Create();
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
};
