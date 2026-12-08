#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }

namespace GUI
{
class GoToForumsMessage : public Messages::Message
{
  public:
    GoToForumsMessage() : Messages::Message()
    {
    }
    static Messages::Message *Create();
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        GoToForumsMessage *p = new GoToForumsMessage(*this);
        return p;
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"GoToForumsMessage");
        return &s_name;
    }
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
} // namespace GUI
