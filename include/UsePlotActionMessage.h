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
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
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
