#pragma once
#include "Messages/GameMessage.h"
#include <windows.h>
#include <new>

class RequestTargetMessage : public Messages::GameMessage
{
  public:
    __forceinline RequestTargetMessage()
    {
        targetType = 0;
        targetFlags = 0;
    }
    unsigned int targetType;
    unsigned int targetFlags;
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
