#pragma once
#include "Messages/Message.h"

class LoadSeededCharactersMessage : public Messages::Message
{
  public:
    LoadSeededCharactersMessage()
    {
    }
    LoadSeededCharactersMessage(const LoadSeededCharactersMessage &other) : Messages::Message(other)
    {
    }
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream)
    {
    }
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
