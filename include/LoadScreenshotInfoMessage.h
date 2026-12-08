#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class LoadScreenshotInfoMessage : public Messages::Message
{
  public:
    LoadScreenshotInfoMessage() : Messages::Message()
    {
        screenshotIndex = 0;
    }
    LoadScreenshotInfoMessage(const LoadScreenshotInfoMessage &other) : Messages::Message(other)
    {
        screenshotIndex = other.screenshotIndex;
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int screenshotIndex;
};
