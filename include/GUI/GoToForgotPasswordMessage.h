#pragma once
#include "Messages/Message.h"
namespace GUI
{
class GoToForgotPasswordMessage : public Messages::Message
{
  public:
    GoToForgotPasswordMessage() : Messages::Message()
    {
    }
    GoToForgotPasswordMessage(const GoToForgotPasswordMessage &other) : Messages::Message(other)
    {
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static void *__cdecl Create(void);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
