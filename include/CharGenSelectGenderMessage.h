#pragma once
#include "Messages/GameMessage.h"
class CharGenSelectGenderMessage : public Messages::GameMessage
{
  public:
    CharGenSelectGenderMessage();
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create();
    unsigned int creatureId;
    int unk8;
    int genderId;
    int rebuildPaperdoll;
};
