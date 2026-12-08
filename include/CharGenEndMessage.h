#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
class CharGenEndMessage : public Messages::GameMessage
{
  public:
    CharGenEndMessage()
    {
        creatureId = 0;
        isLevelUp = 0;
        confirmed = 0;
    }
    CharGenEndMessage(const CharGenEndMessage &other) : Messages::GameMessage(other)
    {
        creatureId = other.creatureId;
        isLevelUp = other.isLevelUp;
        confirmed = other.confirmed;
    }
    static Messages::Message *Create();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void vf0C();
    // The destructor is the implicit one
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    unsigned int creatureId;
    unsigned int isLevelUp;
    unsigned int confirmed;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
