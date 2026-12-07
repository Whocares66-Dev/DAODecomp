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
    static void *__cdecl Create();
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
};
