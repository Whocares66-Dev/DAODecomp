#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
#include <windows.h>
namespace Messages { struct ClassInfo; }
namespace GUI
{
class GoToItemMessage : public Messages::Message
{
  public:
    GoToItemMessage() : Messages::Message()
    {
        itemId = 0;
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
        GoToItemMessage *result = 0;
        result = new GoToItemMessage(*this);
        return result;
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
        static ECBase::ECString s_name(L"GoToItemMessage");
        return &s_name;
    }
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    unsigned int itemId;
    static Messages::Message *Create();
};
} // namespace GUI
