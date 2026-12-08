#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
class CharGenSelectNameMessage : public Messages::GameMessage
{
  public:
    CharGenSelectNameMessage() : Messages::GameMessage()
    {
        creatureId = 0;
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
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int creatureId;
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
};
