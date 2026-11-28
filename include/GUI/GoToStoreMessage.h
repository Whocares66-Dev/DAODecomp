#pragma once
#include "Messages/Message.h"

namespace GUI
{
class GoToStoreMessage : public Messages::Message
{
  public:
    virtual void *GetType(); // override slot 0, matched, 0x00609850
    virtual void *Clone();   // override slot 1, matched, 0x00609880
    virtual void InitType(); // override slot 2, matched, 0x006098F0
    virtual void *GetName(); // new slot 6, matched, 0x00609910
    GoToStoreMessage() : Messages::Message()
    {
    }
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    GoToStoreMessage(const GoToStoreMessage &other) : Messages::Message(other)
    {
    }
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
