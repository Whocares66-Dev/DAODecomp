#pragma once
#include "Messages/GameMessage.h"
class SetBehaviourMessage : public Messages::GameMessage
{
  public:
    SetBehaviourMessage() : Messages::GameMessage()
    {
        field4 = 0;
    }
    SetBehaviourMessage(const SetBehaviourMessage &other) : Messages::GameMessage(other)
    {
        field4 = other.field4;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int field4;
};
