#pragma once
#include "Messages/GameMessage.h"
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
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int creatureId;
    unsigned int attributeId;
    int attributeDelta;
};
