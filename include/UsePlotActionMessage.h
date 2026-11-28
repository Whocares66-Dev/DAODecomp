#pragma once
#include "Messages/GameMessage.h"
class UsePlotActionMessage : public Messages::GameMessage
{
  public:
    UsePlotActionMessage() : unk4(0)
    {
    }
    UsePlotActionMessage(const UsePlotActionMessage &other) : Messages::GameMessage(other), unk4(other.unk4)
    {
    }
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    int unk4;
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
