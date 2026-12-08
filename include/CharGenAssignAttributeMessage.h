#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
class CharGenAssignAttributeMessage : public Messages::GameMessage
{
  public:
    CharGenAssignAttributeMessage() : creatureId(0), attributeId(0), attributeDelta(0)
    {
    }
    CharGenAssignAttributeMessage(const CharGenAssignAttributeMessage &other)
        : Messages::GameMessage(other), creatureId(other.creatureId), attributeId(other.attributeId),
          attributeDelta(other.attributeDelta)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int creatureId;
    unsigned int attributeId;
    int attributeDelta;
};
