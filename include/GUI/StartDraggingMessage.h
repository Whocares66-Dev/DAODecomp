#pragma once
#include "Messages/Message.h"
namespace GUI
{
class StartDraggingMessage : public Messages::Message
{
  public:
    StartDraggingMessage() : Messages::Message(), unk4(0.0f), unk8(0.0f)
    {
    }
    StartDraggingMessage(const StartDraggingMessage &other)
        : Messages::Message(other), unk4(other.unk4), unk8(other.unk8)
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    float unk4;
    float unk8;
};
} // namespace GUI
