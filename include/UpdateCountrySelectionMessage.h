#pragma once
#include "Messages/Message.h"
class UpdateCountrySelectionMessage : public Messages::Message
{
  public:
    UpdateCountrySelectionMessage() : Messages::Message()
    {
        unk4 = 0;
    }
    UpdateCountrySelectionMessage(const UpdateCountrySelectionMessage &other) : Messages::Message(other)
    {
        unk4 = other.unk4;
    }
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    int unk4;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
