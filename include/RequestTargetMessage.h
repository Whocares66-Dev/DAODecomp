#pragma once
#include "Messages/GameMessage.h"
#include <windows.h>
#include <new>
namespace Messages { struct ClassInfo; }

class RequestTargetMessage : public Messages::GameMessage
{
  public:
    RequestTargetMessage()
    {
        targetType = 0;
        targetFlags = 0;
    }
    unsigned int targetType;
    unsigned int targetFlags;
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
