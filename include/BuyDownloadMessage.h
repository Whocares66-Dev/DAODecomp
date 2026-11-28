#pragma once
#include "Messages/Message.h"
using Messages::ClassInfo;
#include "ECBase/ECString.h"
class BuyDownloadMessage : public Messages::Message
{
  public:
    struct GetType
    {
        static unsigned int s_guard;
    };
    BuyDownloadMessage();
    BuyDownloadMessage(const BuyDownloadMessage &other);
    virtual void *GetName();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();

    virtual void Read(void *stream);
    static ClassInfo s_classInfo;
    static void *Create();
    ECBase::ECString name;
};
