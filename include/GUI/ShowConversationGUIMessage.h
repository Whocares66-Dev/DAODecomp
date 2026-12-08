#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }

namespace GUI
{
class ShowConversationGUIMessage : public Messages::Message
{
  public:
    ShowConversationGUIMessage() : Messages::Message()
    {
    }
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new ShowConversationGUIMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"ShowConversationGUIMessage");
        return &s_name;
    }
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
} // namespace GUI
