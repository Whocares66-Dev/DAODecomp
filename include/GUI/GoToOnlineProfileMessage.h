#pragma once
#include "Messages/Message.h"
namespace GUI
{
class GoToOnlineProfileMessage : public Messages::Message
{
  public:
    GoToOnlineProfileMessage() : Messages::Message()
    {
    }
    GoToOnlineProfileMessage(const GoToOnlineProfileMessage &other) : Messages::Message(other)
    {
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static GoToOnlineProfileMessage *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
