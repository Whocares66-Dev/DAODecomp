#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class HideInventoryGUIMessage : public Messages::Message
{
  public:
    HideInventoryGUIMessage()
    {
    }
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new HideInventoryGUIMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"HideInventoryGUIMessage");
        return &s_name;
    }
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
} // namespace GUI
