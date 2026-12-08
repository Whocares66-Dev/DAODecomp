#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class CancelAccountCreationMessage : public Messages::Message
{
  public:
    CancelAccountCreationMessage()
    {
    }
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual ECBase::ECString *GetName();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
