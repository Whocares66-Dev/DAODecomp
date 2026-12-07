#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class UploadSelectedScreenshotsMessage : public Messages::Message
{
  public:
    UploadSelectedScreenshotsMessage()
    {
    }
    UploadSelectedScreenshotsMessage(const UploadSelectedScreenshotsMessage &other) : Messages::Message(other)
    {
    }
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual void *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
