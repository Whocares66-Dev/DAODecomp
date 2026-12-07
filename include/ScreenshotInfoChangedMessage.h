#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class ScreenshotInfoChangedMessage : public Messages::Message
{
  public:
    ScreenshotInfoChangedMessage() : screenshotIndex(0)
    {
    }
    static void *Create();
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int screenshotIndex;
};
