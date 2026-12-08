#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class SelectNoneAllScreenshotsMessage : public Messages::Message
{
  public:
    SelectNoneAllScreenshotsMessage()
    {
    }
    SelectNoneAllScreenshotsMessage(const SelectNoneAllScreenshotsMessage &other) : Messages::Message(other)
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
