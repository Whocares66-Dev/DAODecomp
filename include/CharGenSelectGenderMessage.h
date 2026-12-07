#pragma once
#include "Messages/GameMessage.h"
class CharGenSelectGenderMessage : public Messages::GameMessage
{
  public:
    CharGenSelectGenderMessage();
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create();
    unsigned int creatureId;
    int previousGenderId;
    int genderId;
    int rebuildPaperdoll;
};
