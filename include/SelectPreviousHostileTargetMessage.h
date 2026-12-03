#pragma once
#include "Messages/GameMessage.h"
class SelectPreviousHostileTargetMessage : public Messages::GameMessage
{
  public:
    SelectPreviousHostileTargetMessage()
    {
    }
    SelectPreviousHostileTargetMessage(const SelectPreviousHostileTargetMessage &other) : Messages::GameMessage(other)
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
    static Messages::ClassInfo s_classInfo;
    static Messages::GameMessage *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
