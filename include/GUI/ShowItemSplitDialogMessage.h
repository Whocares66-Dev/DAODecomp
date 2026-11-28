#pragma once
#include "Messages/Message.h"

namespace GUI
{
class ShowItemSplitDialogMessage : public Messages::Message
{
  public:
    ShowItemSplitDialogMessage()
    {
    }
    ShowItemSplitDialogMessage(const ShowItemSplitDialogMessage &other) : Messages::Message(other)
    {
    }
    virtual void Read(void *stream)
    {
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
