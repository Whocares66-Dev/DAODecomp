#pragma once
#include "Messages/GameMessage.h"
class IsValidTargetMessage : public Messages::GameMessage
{
  public:
    IsValidTargetMessage()
    {
        unk4 = 0;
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
    unsigned char unk4;
    static Messages::ClassInfo s_classInfo;
};
