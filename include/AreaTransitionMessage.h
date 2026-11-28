#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
class AreaTransitionMessage : public Messages::GameMessage
{
  public:
    AreaTransitionMessage();
    AreaTransitionMessage(const AreaTransitionMessage &);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create();
    ECBase::ECString fromAreaTag;
    int toPinIndex;
};
