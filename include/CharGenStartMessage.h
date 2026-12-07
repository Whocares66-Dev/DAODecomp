#pragma once
#include "Messages/GameMessage.h"
#include <new>

class CharGenStartMessage : public Messages::GameMessage
{
  public:
    CharGenStartMessage()
    {
        creatureId = 0;
        isLevelUp = 0;
    }
    CharGenStartMessage(const CharGenStartMessage &other) : Messages::GameMessage(other)
    {
        creatureId = other.creatureId;
        isLevelUp = other.isLevelUp;
    }
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int creatureId;
    int isLevelUp;
};
