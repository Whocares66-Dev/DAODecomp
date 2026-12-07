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
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    bool isValidTarget;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
