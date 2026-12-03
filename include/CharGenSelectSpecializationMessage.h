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
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    unsigned int creatureId;
    int specializationId;
    int rebuildPaperdoll;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
