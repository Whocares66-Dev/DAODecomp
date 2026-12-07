#pragma once
#include "Messages/Message.h"

class SelectedGUICharacterChangedMessage : public Messages::Message
{
  public:
    SelectedGUICharacterChangedMessage()
    {
    }
    SelectedGUICharacterChangedMessage(const SelectedGUICharacterChangedMessage &other) : Messages::Message(other)
    {
    }
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
