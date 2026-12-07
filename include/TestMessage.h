#pragma once
#include "Messages/Message.h"
class TestMessage : public Messages::Message
{
  public:
    TestMessage() : Messages::Message()
    {
        value = 0;
    }
    TestMessage(const TestMessage &other) : Messages::Message(other)
    {
        value = other.value;
    }
    static void *Create();
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    int value;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
