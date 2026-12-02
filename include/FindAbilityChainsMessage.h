#pragma once
#include "Messages/GameMessage.h"
class FindAbilityChainsMessage : public Messages::GameMessage
{
  public:
    FindAbilityChainsMessage()
    {
        creatureId = 0;
        abilityKind = 0;
        showInCharGenMask = 0;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    unsigned int creatureId;
    int abilityKind;
    int showInCharGenMask;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
