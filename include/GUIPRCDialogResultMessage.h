#pragma once
#include "Messages/Message.h"

#include <windows.h>
namespace Messages { struct ClassInfo; }

class GUIPRCDialogResultMessage : public Messages::Message
{
  public:
    virtual Messages::ClassInfo *GetType() const; // override slot 0, matched, 0x00723410
    virtual Messages::Message *Clone();   // override slot 1, matched, 0x00723440
    virtual void InitType(); // override slot 2, matched, 0x007234B0
    struct GetType
    {
        static unsigned int s_guard;
    };
    virtual ECBase::ECString *GetName(); // new slot 6, matched, 0x007234D0
    GUIPRCDialogResultMessage() : Messages::Message()
    {
        dialogChoice = 0;
        contentIndex = 0;
    }
    GUIPRCDialogResultMessage(const GUIPRCDialogResultMessage &other) : Messages::Message(other)
    {
        dialogChoice = other.dialogChoice;
        contentIndex = other.contentIndex;
    }
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    int dialogChoice; // +0x4
    int contentIndex; // +0x8
};
