#pragma once
#include "Messages/GameMessage.h"

class CharGenSelectLevelupClassMessage : public Messages::GameMessage
{
  public:
    CharGenSelectLevelupClassMessage() : Messages::GameMessage()
    {
        creatureId = 0;
        classId = 0;
    }
    CharGenSelectLevelupClassMessage(const CharGenSelectLevelupClassMessage &other) : Messages::GameMessage(other)
    {
        creatureId = other.creatureId;
        classId = other.classId;
    }
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    unsigned int creatureId;
    unsigned int classId;
};
