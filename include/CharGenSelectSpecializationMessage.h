#pragma once
#include "Messages/GameMessage.h"
class CharGenSelectSpecializationMessage : public Messages::GameMessage
{
  public:
    CharGenSelectSpecializationMessage() : Messages::GameMessage()
    {
        creatureId = 0;
        specializationId = 0;
        rebuildPaperdoll = 0;
    }
    CharGenSelectSpecializationMessage(const CharGenSelectSpecializationMessage &other) : Messages::GameMessage(other)
    {
        creatureId = other.creatureId;
        specializationId = other.specializationId;
        rebuildPaperdoll = other.rebuildPaperdoll;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~CharGenSelectSpecializationMessage()
    {
    }
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    unsigned int creatureId;
    int specializationId;
    int rebuildPaperdoll;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
