#pragma once
#include "Messages/Message.h"

namespace GUI
{
class HideJournalGUIMessage : public Messages::Message
{
  public:
    static Messages::Message *Create();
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
