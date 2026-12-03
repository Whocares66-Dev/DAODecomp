#pragma once
#include "Messages/Message.h"
namespace GUI
{
class StartDraggingMessage : public Messages::Message
{
  public:
    StartDraggingMessage() : Messages::Message(), x(0.0f), y(0.0f)
    {
    }
    StartDraggingMessage(const StartDraggingMessage &other) : Messages::Message(other), x(other.x), y(other.y)
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    float x;
    float y;
};
} // namespace GUI
