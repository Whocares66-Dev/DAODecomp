#pragma once
#include "Messages/Message.h"
#include <new>
namespace Messages { struct ClassInfo; }
class UpdatePortraitMessage : public Messages::Message
{
  public:
    UpdatePortraitMessage()
    {
    }
    static void *Create();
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
