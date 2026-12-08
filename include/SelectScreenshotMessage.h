#pragma once
#include "Messages/Message.h"
namespace Messages { struct ClassInfo; }
class SelectScreenshotMessage : public Messages::Message
{
  public:
    SelectScreenshotMessage() : Messages::Message()
    {
        screenshotIndex = 0;
        isSelected = 0;
    }
    SelectScreenshotMessage(const SelectScreenshotMessage &other) : Messages::Message(other)
    {
        screenshotIndex = other.screenshotIndex;
        isSelected = other.isSelected;
    }
    static Messages::Message *Create();
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    int screenshotIndex;
    bool isSelected;
};
