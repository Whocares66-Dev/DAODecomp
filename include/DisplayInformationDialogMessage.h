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
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual void *GetName();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create();
    int dialogId;
};
