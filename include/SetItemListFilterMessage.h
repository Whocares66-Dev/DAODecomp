#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class SetItemListFilterMessage : public Messages::Message
{
  public:
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    SetItemListFilterMessage() : Messages::Message()
    {
        filterKey = 0;
    }
    SetItemListFilterMessage(const SetItemListFilterMessage &other) : Messages::Message(other)
    {
        filterKey = other.filterKey;
    }
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    unsigned int filterKey;
};
