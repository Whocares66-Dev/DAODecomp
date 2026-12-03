#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace GUI
{
class GoToGuiWithFollowerMessage : public Messages::Message
{
  public:
    GoToGuiWithFollowerMessage();
    GoToGuiWithFollowerMessage(const GoToGuiWithFollowerMessage &other);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(void *stream);
    virtual void *GetName();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    ECBase::ECString name;
    int followerId;
    static void *Create();
};
} // namespace GUI
