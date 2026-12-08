#pragma once

#include "PartyBackpackChangedMessage.h"
namespace Messages { struct ClassInfo; }

class StoreChangedMessage : public Messages::Message
{
  public:
    virtual Messages::ClassInfo *GetType() const; // override slot 0, matched, 0x00729160
    virtual Messages::Message *Clone();   // override slot 1, matched, 0x00729190
    virtual void InitType(); // override slot 2, matched, 0x00729200
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual ECBase::ECString *GetName(); // new slot 6, matched, 0x00729220
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
