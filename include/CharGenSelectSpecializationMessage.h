#pragma once
#include "Messages/GameMessage.h"
class CharGenSelectSpecializationMessage : public Messages::GameMessage
{
  public:
    CharGenSelectSpecializationMessage() : Messages::GameMessage()
    {
        unk4 = 0;
        unk8 = 0;
        unkC = 0;
    }
    CharGenSelectSpecializationMessage(const CharGenSelectSpecializationMessage &other) : Messages::GameMessage(other)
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
    virtual ~CharGenSelectSpecializationMessage()
    {
    }
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
    int unk8;
    int unkC;
    static Messages::ClassInfo s_classInfo;
};
