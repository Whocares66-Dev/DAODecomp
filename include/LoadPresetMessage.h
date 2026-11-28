#pragma once
#include "Messages/GameMessage.h"
class LoadPresetMessage : public Messages::GameMessage
{
  public:
    LoadPresetMessage() : Messages::GameMessage()
    {
        unk4 = 0;
        unk8 = 0;
    }
    LoadPresetMessage(const LoadPresetMessage &other) : Messages::GameMessage(other)
    {
        unk4 = other.unk4;
        unk8 = other.unk8;
    }
    static void *Create();
    virtual void Read(void *ar);
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf20();
    virtual void vf24();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int unk4;
    int unk8;
};
