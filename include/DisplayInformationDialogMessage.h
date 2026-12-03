#pragma once
#include "Messages/Message.h"
#include <new>
class DisplayInformationDialogMessage : public Messages::Message
{
  public:
    DisplayInformationDialogMessage() : Messages::Message()
    {
        dialogId = 0;
    }
    DisplayInformationDialogMessage(const DisplayInformationDialogMessage &other) : Messages::Message(other)
    {
        dialogId = other.dialogId;
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create();
    int dialogId;
};
