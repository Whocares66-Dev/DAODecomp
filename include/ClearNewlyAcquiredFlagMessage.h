#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class ClearNewlyAcquiredFlagMessage : public Messages::Message
{
  public:
    virtual Messages::ClassInfo *GetType() const;         // override slot 0, matched, 0x00730FC0
    virtual Messages::Message *Clone();           // override slot 1, matched, 0x00730FF0
    virtual void InitType();         // override slot 2, matched, 0x00731060
    virtual void Read(Messages::DataStream *stream); // override slot 5, matched, 0x007749C0
    virtual ECBase::ECString *GetName();         // new slot 6, matched, 0x00731080
    ClearNewlyAcquiredFlagMessage() : Messages::Message()
    {
        itemId = 0;
    }
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int itemId; // +0x4
};
