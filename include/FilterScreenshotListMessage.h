#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class FilterScreenshotListMessage : public Messages::Message
{
  public:
    FilterScreenshotListMessage() : filterType(0)
    {
    }
    FilterScreenshotListMessage(const FilterScreenshotListMessage &other)
        : Messages::Message(other), filterType(other.filterType)
    {
    }
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::Message *Create();
    int filterType;
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
