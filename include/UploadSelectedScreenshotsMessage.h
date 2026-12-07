#pragma once
#include "Messages/Message.h"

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
