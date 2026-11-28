#pragma once
#include "Messages/GameMessage.h"

class LoadGameMessage : public Messages::GameMessage
{
  public:
    struct GetType
    {
        static unsigned int s_guard;
    };
    LoadGameMessage() : Messages::GameMessage()
    {
        field4 = 0;
        field8 = 0;
    }
    LoadGameMessage(const LoadGameMessage &other) : Messages::GameMessage(other)
    {
        field4 = other.field4;
        field8 = other.field8;
    }
    static void *Create();
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static Messages::ClassInfo s_classInfo;
    int field4;
    int field8;
};
