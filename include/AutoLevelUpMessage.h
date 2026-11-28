#pragma once
#include "Messages/GameMessage.h"

class AutoLevelUpMessage : public Messages::GameMessage
{
  public:
    AutoLevelUpMessage(int value);
    AutoLevelUpMessage() : value(0)
    {
    }
    static void *Create();
    virtual void Read(void *stream); // slot 5, 0x007749C0 (folded:
                                     // Messages::Message::Read_UInt)
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    struct GetType
    {
        static int s_guard;
    };
    virtual void *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    int value;
};
