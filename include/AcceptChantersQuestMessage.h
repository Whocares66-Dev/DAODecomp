#pragma once
#include "Messages/GameMessage.h"
#include <new>
#include <stdlib.h>
namespace Messages { struct ClassInfo; }

class AcceptChantersQuestMessage : public Messages::GameMessage
{
  public:
    AcceptChantersQuestMessage() : questIndex(0)
    {
    }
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
    unsigned int questIndex;
};
