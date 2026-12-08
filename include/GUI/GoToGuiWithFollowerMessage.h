#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class GoToGuiWithFollowerMessage : public Messages::Message
{
  public:
    GoToGuiWithFollowerMessage();
    GoToGuiWithFollowerMessage(const GoToGuiWithFollowerMessage &other);
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new GoToGuiWithFollowerMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual void vf0C();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"GoToGuiWithFollowerMessage");
        return &s_name;
    }
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    ECBase::ECString name;
    unsigned int followerId;
    static Messages::Message *Create();
};
} // namespace GUI
