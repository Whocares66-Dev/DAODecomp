#pragma once
#include "Messages/GameMessage.h"
class IsValidTargetMessage : public Messages::GameMessage
{
  public:
    IsValidTargetMessage()
    {
        isValidTarget = false;
    }
    static void *Create();
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    bool isValidTarget;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
