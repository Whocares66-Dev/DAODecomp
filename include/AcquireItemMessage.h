#pragma once
#include "Messages/GameMessage.h"
class AcquireItemMessage : public Messages::GameMessage
{
  public:
    AcquireItemMessage() : field_0x4(0)
    {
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
    int field_0x4;
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
