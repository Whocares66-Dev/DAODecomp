#pragma once
#include "Messages/GameMessage.h"
class UsePlotActionMessage : public Messages::GameMessage
{
  public:
    UsePlotActionMessage() : plotActionIndex(0)
    {
    }
    UsePlotActionMessage(const UsePlotActionMessage &other)
        : Messages::GameMessage(other), plotActionIndex(other.plotActionIndex)
    {
    }
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    int plotActionIndex;
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
