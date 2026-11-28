#pragma once
#include "Messages/Message.h"

#include <windows.h>

class GUIPRCDialogResultMessage : public Messages::Message
{
  public:
    virtual void *GetType(); // override slot 0, matched, 0x00723410
    virtual void *Clone();   // override slot 1, matched, 0x00723440
    virtual void InitType(); // override slot 2, matched, 0x007234B0
    struct GetType
    {
        static unsigned int s_guard;
    };
    virtual void *GetName(); // new slot 6, matched, 0x007234D0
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
    virtual void Read(void *stream);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    int dialogChoice; // +0x4 own, 2 files
    int contentIndex; // +0x8 own, 2 files
};
