#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class ViewTOSMessage : public Messages::Message
{
  public:
    ViewTOSMessage() : Messages::Message()
    {
    }
    ViewTOSMessage(const ViewTOSMessage &other) : Messages::Message(other)
    {
    }
    static Messages::Message *__cdecl Create();
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
