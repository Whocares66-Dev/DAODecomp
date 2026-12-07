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
    unsigned int questIndex;
};
