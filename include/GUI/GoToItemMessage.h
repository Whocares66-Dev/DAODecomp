#pragma once
#include "Messages/Message.h"
#include <windows.h>
namespace GUI
{
class GoToItemMessage : public Messages::Message
{
  public:
    GoToItemMessage() : Messages::Message()
    {
        field4 = 0;
    }
    GoToItemMessage(const GoToItemMessage &other) : Messages::Message(other)
    {
        field4 = other.field4;
    }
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
    int field4;
    static void *Create();
};
} // namespace GUI
