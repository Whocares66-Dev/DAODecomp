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
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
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
