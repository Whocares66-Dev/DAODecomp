#pragma once
#include "Messages/GameMessage.h"
#include <new>
#include <stdlib.h>

class AcceptChantersQuestMessage : public Messages::GameMessage
{
  public:
    AcceptChantersQuestMessage() : questIndex(0)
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
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int questIndex;
};
