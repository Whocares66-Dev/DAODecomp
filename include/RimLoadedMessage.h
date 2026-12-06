#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
class RimLoadedMessage : public Messages::GameMessage
{
  public:
    RimLoadedMessage();
    RimLoadedMessage(const RimLoadedMessage &other);
    RimLoadedMessage(const ECBase::ECString &name);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    ECBase::ECString rimName;
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
