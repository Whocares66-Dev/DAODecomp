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
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int creatureId;
    static void *Create();
    static Messages::ClassInfo s_classInfo;
};
