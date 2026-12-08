#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class UnselectAllScreenshotsMessage : public Messages::Message
{
  public:
    UnselectAllScreenshotsMessage()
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
