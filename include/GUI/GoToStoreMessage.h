#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }

namespace GUI
{
class GoToStoreMessage : public Messages::Message
{
  public:
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    } // override slot 0, matched, 0x00609850
    virtual Messages::Message *Clone()
    {
        return new GoToStoreMessage(*this);
    } // override slot 1, matched, 0x00609880
    virtual void InitType()
    {
        StaticClassInfo();
    } // override slot 2, matched, 0x006098F0
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"GoToStoreMessage");
        return &s_name;
    } // new slot 6, matched, 0x00609910
    GoToStoreMessage() : Messages::Message()
    {
    }
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    GoToStoreMessage(const GoToStoreMessage &other) : Messages::Message(other)
    {
    }
};
} // namespace GUI
