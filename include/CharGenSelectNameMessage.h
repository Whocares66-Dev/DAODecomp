#pragma once
#include "Messages/GameMessage.h"
class CharGenSelectNameMessage : public Messages::GameMessage
{
  public:
    CharGenSelectNameMessage() : Messages::GameMessage()
    {
        creatureId = 0;
    }
    CharGenSelectNameMessage(const CharGenSelectNameMessage &other)
        : Messages::GameMessage(other), creatureId(other.creatureId)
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
    unsigned int creatureId;
    static void *Create();
    static Messages::ClassInfo s_classInfo;
};
