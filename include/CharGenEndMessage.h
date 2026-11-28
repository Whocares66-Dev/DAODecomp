#pragma once
#include "Messages/GameMessage.h"
class CharGenEndMessage : public Messages::GameMessage
{
  public:
    CharGenEndMessage()
    {
        unk4 = 0;
        unk8 = 0;
        unkC = 0;
    }
    CharGenEndMessage(const CharGenEndMessage &other) : Messages::GameMessage(other)
    {
        unk4 = other.unk4;
        unk8 = other.unk8;
        unkC = other.unkC;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~CharGenEndMessage()
    {
    }
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    int unk4, unk8, unkC;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
