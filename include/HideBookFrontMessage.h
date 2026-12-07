#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class HideBookFrontMessage : public Messages::Message
{
  public:
    HideBookFrontMessage()
    {
    }
    HideBookFrontMessage(const HideBookFrontMessage &other) : Messages::Message(other)
    {
    }
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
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
