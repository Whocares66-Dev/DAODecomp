#pragma once
#include "Messages/Message.h"

namespace GUI
{
class ShowJournalGUIMessage : public Messages::Message
{
  public:
    ShowJournalGUIMessage()
    {
    }
    ShowJournalGUIMessage(const ShowJournalGUIMessage &other) : Messages::Message(other)
    {
    }
    static Messages::Message *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
