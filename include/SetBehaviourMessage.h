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
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int field4;
};
