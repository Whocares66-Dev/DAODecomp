#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class GoToForgotPasswordMessage : public Messages::Message
{
  public:
    GoToForgotPasswordMessage() : Messages::Message()
    {
    }
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new GoToForgotPasswordMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"GoToForgotPasswordMessage");
        return &s_name;
    }
    static Messages::Message *__cdecl Create(void);
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
} // namespace GUI
