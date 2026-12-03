#pragma once
#include "Messages/GameMessage.h"
class ConsumeTutorialMessage : public Messages::GameMessage
{
  public:
    ConsumeTutorialMessage()
    {
        flag4 = 0;
    }
    ConsumeTutorialMessage(const ConsumeTutorialMessage &other) : Messages::GameMessage(other)
    {
        flag4 = other.flag4;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    unsigned char flag4;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
