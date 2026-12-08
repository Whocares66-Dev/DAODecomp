#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class GoToOnlineProfileMessage : public Messages::Message
{
  public:
    GoToOnlineProfileMessage() : Messages::Message()
    {
    }
    virtual Messages::ClassInfo *GetType() const
    {
        if ((GetType::s_guard & 1) == 0)
        {
            GetType::s_guard = GetType::s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
        return &s_classInfo;
    }
    virtual Messages::Message *Clone()
    {
        return new GoToOnlineProfileMessage(*this);
    }
    virtual void InitType()
    {
        if ((GetType::s_guard & 1) == 0)
        {
            GetType::s_guard = GetType::s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"GoToOnlineProfileMessage");
        return &s_name;
    }
    static GoToOnlineProfileMessage *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
