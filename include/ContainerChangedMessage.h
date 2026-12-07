#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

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
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
