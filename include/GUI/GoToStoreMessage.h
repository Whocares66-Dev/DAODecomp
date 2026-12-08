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
        if ((GetType::s_guard & 1) == 0)
        {
            GetType::s_guard = GetType::s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
        return &s_classInfo;
    } // override slot 0, matched, 0x00609850
    virtual Messages::Message *Clone()
    {
        return new GoToStoreMessage(*this);
    } // override slot 1, matched, 0x00609880
    virtual void InitType()
    {
        if ((GetType::s_guard & 1) == 0)
        {
            GetType::s_guard = GetType::s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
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
    static Messages::ClassInfo s_classInfo;
    GoToStoreMessage(const GoToStoreMessage &other) : Messages::Message(other)
    {
    }
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
