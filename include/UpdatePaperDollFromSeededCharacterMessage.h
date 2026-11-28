#pragma once
#include "Messages/Message.h"

class UpdatePaperDollFromSeededCharacterMessage : public Messages::Message
{
  public:
    UpdatePaperDollFromSeededCharacterMessage() : Messages::Message()
    {
        unk4 = 0;
    }
    UpdatePaperDollFromSeededCharacterMessage(const UpdatePaperDollFromSeededCharacterMessage &other)
        : Messages::Message(other)
    {
        unk4 = other.unk4;
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
    int unk4;
};
