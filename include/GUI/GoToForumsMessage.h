#pragma once
#include "Messages/Message.h"

namespace GUI
{
class GoToForumsMessage : public Messages::Message
{
  public:
    GoToForumsMessage() : Messages::Message()
    {
    }
    GoToForumsMessage(const GoToForumsMessage &other) : Messages::Message(other)
    {
    }
    static void *Create();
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
} // namespace GUI
