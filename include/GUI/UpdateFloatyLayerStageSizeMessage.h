#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class UpdateFloatyLayerStageSizeMessage : public Messages::Message
{
  public:
    UpdateFloatyLayerStageSizeMessage() : width(0), height(0)
    {
    }
    static UpdateFloatyLayerStageSizeMessage *Create();
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new UpdateFloatyLayerStageSizeMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"UpdateFloatyLayerStageSizeMessage");
        return &s_name;
    }
    virtual void Read(Messages::DataStream *ar);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    int width;
    int height;
};
} // namespace GUI
