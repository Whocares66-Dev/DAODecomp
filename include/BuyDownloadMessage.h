#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"

using Messages::ClassInfo;

class BuyDownloadMessage : public Messages::Message
{
  public:
    BuyDownloadMessage();
    BuyDownloadMessage(const BuyDownloadMessage &other);
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();

    virtual void Read(Messages::DataStream *stream);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    static Messages::Message *Create();
    ECBase::ECString name;
};
