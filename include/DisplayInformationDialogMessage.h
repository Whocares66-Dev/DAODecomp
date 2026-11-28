#pragma once
#include "Messages/Message.h"
#include <new>
class DisplayInformationDialogMessage : public Messages::Message
{
  public:
    DisplayInformationDialogMessage() : Messages::Message()
    {
        field4 = 0;
    }
    DisplayInformationDialogMessage(const DisplayInformationDialogMessage &other) : Messages::Message(other)
    {
        field4 = other.field4;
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
    int field4;
};
