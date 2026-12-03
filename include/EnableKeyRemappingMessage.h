#pragma once
#include "Messages/GameMessage.h"

#include "ECBase/ECString.h"

class EnableKeyRemappingMessage : public Messages::GameMessage
{
  public:
    EnableKeyRemappingMessage();
    EnableKeyRemappingMessage(const EnableKeyRemappingMessage &other);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static Messages::ClassInfo s_classInfo;
    ECBase::ECString name;
    unsigned int bindingSlot;
    static void *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
