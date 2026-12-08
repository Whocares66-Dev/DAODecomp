#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class RetryDownloadOrInstallMessage : public Messages::Message
{
  public:
    RetryDownloadOrInstallMessage() : Messages::Message(), downloadIndex(0)
    {
    }
    static Messages::Message *Create();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int downloadIndex;
};
