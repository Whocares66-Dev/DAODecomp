#pragma once
#include "Messages/GameMessage.h"
#include <new>
namespace Messages { struct ClassInfo; }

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
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int creatureId;
    unsigned int isLevelUp;
};
