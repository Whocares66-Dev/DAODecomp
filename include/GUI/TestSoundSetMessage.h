#pragma once
#include "Messages/Message.h"
namespace GUI
{
class TestSoundSetMessage : public Messages::Message
{
  public:
    TestSoundSetMessage()
    {
        unk4 = 0;
    }
    TestSoundSetMessage(const TestSoundSetMessage &other) : Messages::Message(other)
    {
        unk4 = other.unk4;
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int unk4;
};
} // namespace GUI
