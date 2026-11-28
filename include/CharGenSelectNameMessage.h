#pragma once
#include "Messages/GameMessage.h"
class CharGenSelectNameMessage : public Messages::GameMessage
{
  public:
    CharGenSelectNameMessage() : Messages::GameMessage()
    {
        data4 = 0;
    }
    CharGenSelectNameMessage(const CharGenSelectNameMessage &other) : Messages::GameMessage(other), data4(other.data4)
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    struct GetType
    {
        static unsigned int s_guard;
    };
    int data4;
    static void *Create();
    static Messages::ClassInfo s_classInfo;
};
