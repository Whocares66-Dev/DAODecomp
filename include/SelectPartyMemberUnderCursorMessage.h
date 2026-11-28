#pragma once
#include "Messages/GameMessage.h"
class SelectPartyMemberUnderCursorMessage : public Messages::GameMessage
{
  public:
    SelectPartyMemberUnderCursorMessage()
    {
        flag4 = 0;
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned char flag4;
};
