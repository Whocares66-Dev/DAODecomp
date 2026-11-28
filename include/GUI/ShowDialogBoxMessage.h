#pragma once
#include "Messages/Message.h"
namespace GUI
{
class ShowDialogBoxMessage : public Messages::Message
{
  public:
    ShowDialogBoxMessage() : Messages::Message()
    {
    }
    ShowDialogBoxMessage(const ShowDialogBoxMessage &other) : Messages::Message(other)
    {
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void *GetName();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
