#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class PartyBackpackChangedMessage : public Messages::Message
{
  public:
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    static void *Create();
};
