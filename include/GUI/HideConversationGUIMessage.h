#pragma once
#include "Messages/Message.h"
#include <new>

namespace GUI
{
class HideConversationGUIMessage : public Messages::Message
{
  public:
    HideConversationGUIMessage()
    {
    }
    HideConversationGUIMessage(const HideConversationGUIMessage &other) : Messages::Message(other)
    {
    }
    static Messages::Message *Create();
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
