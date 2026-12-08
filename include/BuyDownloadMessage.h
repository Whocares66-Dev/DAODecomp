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
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();

    virtual void Read(Messages::DataStream *stream);
    static ClassInfo s_classInfo;
    static Messages::Message *Create();
    ECBase::ECString name;
};
