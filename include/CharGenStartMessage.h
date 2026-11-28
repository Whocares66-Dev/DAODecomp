#pragma once
#include "Messages/GameMessage.h"
#include <new>

class CharGenStartMessage : public Messages::GameMessage
{
  public:
    CharGenStartMessage()
    {
        field4 = 0;
        field8 = 0;
    }
    CharGenStartMessage(const CharGenStartMessage &other) : Messages::GameMessage(other)
    {
        field4 = other.field4;
        field8 = other.field8;
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int field4;
    int field8;
};
