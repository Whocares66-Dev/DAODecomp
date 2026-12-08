#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class HideBookBackMessage : public Messages::Message
{
  public:
    HideBookBackMessage()
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
