#pragma once
#include "Messages/Message.h"
class SetItemListFilterMessage : public Messages::Message
{
  public:
    struct GetType
    {
        static unsigned int s_guard;
    };
    typedef struct GetType GetTypeGuard;
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    SetItemListFilterMessage() : Messages::Message()
    {
        unk4 = 0;
    }
    SetItemListFilterMessage(const SetItemListFilterMessage &other) : Messages::Message(other)
    {
        unk4 = other.unk4;
    }
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    int unk4;
};
