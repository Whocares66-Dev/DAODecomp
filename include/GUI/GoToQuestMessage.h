#pragma once
#include "Messages/Message.h"
#include "VC8StringOperations.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class GoToQuestMessage : public Messages::Message
{
  public:
    GoToQuestMessage();
    GoToQuestMessage(const GoToQuestMessage &other);
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new GoToQuestMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"GoToQuestMessage");
        return &s_name;
    }
    virtual void Read(Messages::DataStream *ar);
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    ECBase::ECString text; // +0x04
    bool flag;
};
} // namespace GUI
