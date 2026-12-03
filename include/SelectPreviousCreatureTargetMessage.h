#pragma once
#include "Messages/GameMessage.h"

class SelectPreviousCreatureTargetMessage : public Messages::GameMessage
{
  public:
    SelectPreviousCreatureTargetMessage()
    {
    }
    SelectPreviousCreatureTargetMessage(const SelectPreviousCreatureTargetMessage &other) : Messages::GameMessage(other)
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
