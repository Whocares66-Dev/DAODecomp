#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }

class UploadScreenshotsMessage : public Messages::Message
{
  public:
    UploadScreenshotsMessage()
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream)
    {
    }
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
