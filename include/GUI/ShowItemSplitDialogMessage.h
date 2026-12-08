#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }

namespace GUI
{
class ShowItemSplitDialogMessage : public Messages::Message
{
  public:
    ShowItemSplitDialogMessage()
    {
    }
    virtual void Read(Messages::DataStream *stream)
    {
    }
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new GUI::ShowItemSplitDialogMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"ShowItemSplitDialogMessage");
        return &s_name;
    }
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
} // namespace GUI
