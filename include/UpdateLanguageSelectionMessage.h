#pragma once
#include "Messages/Message.h"
class UpdateLanguageSelectionMessage : public Messages::Message
{
  public:
    UpdateLanguageSelectionMessage() : Messages::Message()
    {
        unk4 = 0;
    }
    UpdateLanguageSelectionMessage(const UpdateLanguageSelectionMessage &other) : Messages::Message(other)
    {
        unk4 = other.unk4;
    }
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    void *GetType2();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int unk4;
};
