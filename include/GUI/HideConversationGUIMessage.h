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
        if ((GetType::s_guard & 1) == 0)
        {
            GetType::s_guard = GetType::s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
        return &s_classInfo;
    }
    virtual Messages::Message *Clone()
    {
        return new GUI::HideConversationGUIMessage(*this);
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
        static ECBase::ECString s_name(L"HideConversationGUIMessage");
        return &s_name;
    }
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
