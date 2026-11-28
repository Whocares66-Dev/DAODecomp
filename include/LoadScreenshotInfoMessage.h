#pragma once
#include "Messages/Message.h"
class LoadScreenshotInfoMessage : public Messages::Message
{
  public:
    LoadScreenshotInfoMessage() : Messages::Message()
    {
        unk4 = 0;
    }
    LoadScreenshotInfoMessage(const LoadScreenshotInfoMessage &other) : Messages::Message(other)
    {
        unk4 = other.unk4;
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int unk4;
};
