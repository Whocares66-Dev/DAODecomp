#pragma once
#include "Messages/Message.h"
class RetryDownloadOrInstallMessage : public Messages::Message
{
  public:
    RetryDownloadOrInstallMessage() : Messages::Message(), downloadIndex(0)
    {
    }
    RetryDownloadOrInstallMessage(const RetryDownloadOrInstallMessage &other)
        : Messages::Message(other), downloadIndex(other.downloadIndex)
    {
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    int downloadIndex;
};
