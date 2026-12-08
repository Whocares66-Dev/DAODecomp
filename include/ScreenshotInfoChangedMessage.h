#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class ScreenshotInfoChangedMessage : public Messages::Message
{
  public:
    ScreenshotInfoChangedMessage() : screenshotIndex(0)
    {
    }
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int screenshotIndex;
};
