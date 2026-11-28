#pragma once
#include "Messages/GameMessage.h"

class MakeDonationMessage : public Messages::GameMessage
{
  public:
    MakeDonationMessage()
    {
        unk4 = 0;
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int unk4; // Read uses the unsigned-int stream slot at 0x007749C0.
};
