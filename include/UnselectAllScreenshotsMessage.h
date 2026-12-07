#pragma once
#include "Messages/Message.h"

class UnselectAllScreenshotsMessage : public Messages::Message
{
  public:
    UnselectAllScreenshotsMessage()
    {
    }
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
