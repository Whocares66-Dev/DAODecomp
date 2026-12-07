#pragma once
#include "Messages/Message.h"

class LoadModuleSkipUnauthorizedMessage : public Messages::Message
{
  public:
    LoadModuleSkipUnauthorizedMessage() : Messages::Message()
    {
    }
    LoadModuleSkipUnauthorizedMessage(const LoadModuleSkipUnauthorizedMessage &other) : Messages::Message(other)
    {
    }
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
