#pragma once
#include "Messages/Message.h"

namespace GUI
{
class ShowConversationGUIMessage : public Messages::Message
{
  public:
    ShowConversationGUIMessage() : Messages::Message()
    {
    }
    ShowConversationGUIMessage(const ShowConversationGUIMessage &other) : Messages::Message(other)
    {
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
