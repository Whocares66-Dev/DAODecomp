#pragma once
#include "Messages/Message.h"
struct ClassInfoRecord
{
    void *unk0;
    void *parent;
};
class RetryDownloadOrInstallMessage : public Messages::Message
{
  public:
    RetryDownloadOrInstallMessage() : Messages::Message(), unk4(0)
    {
    }
    RetryDownloadOrInstallMessage(const RetryDownloadOrInstallMessage &other)
        : Messages::Message(other), unk4(other.unk4)
    {
    }
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    static ClassInfoRecord s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    void *unk4;
};
