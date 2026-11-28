#pragma once
#include "Messages/GameMessage.h"
class DisableKeyRemappingMessage : public Messages::GameMessage
{
  public:
    DisableKeyRemappingMessage()
    {
    }
    DisableKeyRemappingMessage(const DisableKeyRemappingMessage &other) : Messages::GameMessage(other)
    {
    }
    virtual void Read(void *stream)
    {
    }
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    static Messages::Message *Create();
    struct GetType
    {
        static unsigned int s_guard; // 0x00C37AB0
    };
};
