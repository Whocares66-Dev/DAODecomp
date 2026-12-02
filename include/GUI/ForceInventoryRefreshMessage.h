#pragma once
#include "Messages/Message.h"

namespace GUI
{
class ForceInventoryRefreshMessage : public Messages::Message
{
  public:
    ForceInventoryRefreshMessage() : Messages::Message()
    {
    }
    ForceInventoryRefreshMessage(const ForceInventoryRefreshMessage &other) : Messages::Message(other)
    {
    }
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
    static void *Create();
};
} // namespace GUI
