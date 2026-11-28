#pragma once
#include "Messages/GameMessage.h"

class CharGenSelectLevelupClassMessage : public Messages::GameMessage
{
  public:
    CharGenSelectLevelupClassMessage() : Messages::GameMessage()
    {
        unk4 = 0;
        unk8 = 0;
    }
    CharGenSelectLevelupClassMessage(const CharGenSelectLevelupClassMessage &other) : Messages::GameMessage(other)
    {
        unk4 = other.unk4;
        unk8 = other.unk8;
    }
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    int unk4;
    int unk8;
};
