#pragma once
#include "Messages/Message.h"
namespace GUI
{
class StopDraggingMessage : public Messages::Message
{
  public:
    StopDraggingMessage() : Messages::Message()
    {
        cancelled = 0;
    }
    StopDraggingMessage(const StopDraggingMessage &other) : Messages::Message(other), cancelled(other.cancelled)
    {
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    unsigned char cancelled;
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
