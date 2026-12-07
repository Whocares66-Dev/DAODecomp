#pragma once
#include "Messages/Message.h"

class SelectNoneAllScreenshotsMessage : public Messages::Message
{
  public:
    SelectNoneAllScreenshotsMessage()
    {
    }
    SelectNoneAllScreenshotsMessage(const SelectNoneAllScreenshotsMessage &other) : Messages::Message(other)
    {
    }
    virtual void *GetName();
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
