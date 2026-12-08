#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
#include <new>
namespace Messages { struct ClassInfo; }

namespace GUI
{
class HideConversationGUIMessage : public Messages::Message
{
  public:
    HideConversationGUIMessage()
    {
    }
    static Messages::Message *Create();
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new GUI::HideConversationGUIMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"HideConversationGUIMessage");
        return &s_name;
    }
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
} // namespace GUI
