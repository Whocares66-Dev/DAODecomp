#pragma once
#include "Messages/GameMessage.h"
class PauseMessage : public Messages::GameMessage
{
  public:
    PauseMessage()
    {
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void *GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
