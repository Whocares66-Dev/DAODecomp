#pragma once
#include "Messages/GameMessage.h"
#include <windows.h>
#include <new>

class RequestTargetMessage : public Messages::GameMessage
{
  public:
    __forceinline RequestTargetMessage()
    {
        unk4 = 0;
        unk8 = 0;
    }
    __forceinline RequestTargetMessage(const RequestTargetMessage &other) : Messages::GameMessage(other)
    {
        unk4 = other.unk4;
        unk8 = other.unk8;
    }
    unsigned int unk4;
    unsigned int unk8;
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
};
