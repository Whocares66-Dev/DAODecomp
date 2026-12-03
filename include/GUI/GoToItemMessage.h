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
        itemId = 0;
    }
    GoToItemMessage(const GoToItemMessage &other) : Messages::Message(other)
    {
        itemId = other.itemId;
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
    int itemId;
    static void *Create();
};
} // namespace GUI
