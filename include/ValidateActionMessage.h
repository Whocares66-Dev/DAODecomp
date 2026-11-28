#pragma once
#include "Messages/GameMessage.h"
class ValidateActionMessage : public Messages::GameMessage
{
  public:
    ValidateActionMessage()
    {
        data4 = 0;
    }
    ValidateActionMessage(const ValidateActionMessage &other) : Messages::GameMessage(other)
    {
        data4 = other.data4;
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
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int data4;
};
