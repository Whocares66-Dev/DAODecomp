#pragma once
#include "Messages/Message.h"
namespace GUI
{
class StopDraggingMessage : public Messages::Message
{
  public:
    StopDraggingMessage() : Messages::Message()
    {
        field_0x4 = 0;
    }
    StopDraggingMessage(const StopDraggingMessage &other) : Messages::Message(other), field_0x4(other.field_0x4)
    {
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    unsigned char field_0x4;
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
