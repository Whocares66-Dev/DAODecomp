#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class InstallContentMessage : public Messages::Message
{
  public:
    InstallContentMessage()
    {
        flag4 = 0;
    }
    static void *Create();
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    unsigned char flag4;
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
