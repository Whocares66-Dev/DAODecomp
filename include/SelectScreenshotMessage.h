#pragma once
#include "Messages/Message.h"
class SelectScreenshotMessage : public Messages::Message
{
  public:
    SelectScreenshotMessage() : Messages::Message()
    {
        unk4 = 0;
        unk8 = 0;
    }
    SelectScreenshotMessage(const SelectScreenshotMessage &other) : Messages::Message(other)
    {
        unk4 = other.unk4;
        unk8 = other.unk8;
    }
    static void *Create();
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int unk4;
    unsigned char unk8;
};
