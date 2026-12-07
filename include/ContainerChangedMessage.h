#pragma once
#include "Messages/Message.h"

class ContainerChangedMessage : public Messages::Message
{
  public:
    ContainerChangedMessage()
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
