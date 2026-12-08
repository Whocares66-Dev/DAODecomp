#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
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
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    int value;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
