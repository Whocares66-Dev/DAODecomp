#pragma once
#include "Messages/GameMessage.h"

class PerformAbilityMessage : public Messages::GameMessage
{
  public:
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    PerformAbilityMessage() : unk4(0), unk8(0), unkC(0)
    {
    }
    static void *Create();
    int unk4;
    int unk8;
    int unkC;
};
