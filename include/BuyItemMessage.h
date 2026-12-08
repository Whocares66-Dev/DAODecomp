#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class BuyItemMessage : public Messages::Message
{
  public:
    BuyItemMessage()
    {
        creatureId = 0;
        itemId = 0;
        count = 0;
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    unsigned int creatureId;
    unsigned int itemId;
    int count;
};
