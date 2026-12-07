#pragma once
#include "Messages/Message.h"
class SetBackpackSortMessage : public Messages::Message
{
  public:
    SetBackpackSortMessage() : Messages::Message()
    {
        sortMode = 0;
    }
    SetBackpackSortMessage(const SetBackpackSortMessage &other) : Messages::Message(other)
    {
        sortMode = other.sortMode;
    }
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual void *GetName();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int sortMode;
};
