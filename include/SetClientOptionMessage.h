#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"

class SetClientOptionMessage : public Messages::GameMessage
{
  public:
    SetClientOptionMessage();
    SetClientOptionMessage(const SetClientOptionMessage &other);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual ~SetClientOptionMessage();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    ECBase::ECString name;
    ECBase::ECString value;
};
