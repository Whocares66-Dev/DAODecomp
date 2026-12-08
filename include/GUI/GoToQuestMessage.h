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
        if ((GetType::s_guard & 1) == 0)
        {
            GetType::s_guard = GetType::s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
        return &s_classInfo;
    }
    virtual Messages::Message *Clone()
    {
        return new GoToQuestMessage(*this);
    }
    virtual void InitType()
    {
        if ((GetTypeGuard::s_guard & 1) == 0)
        {
            GetTypeGuard::s_guard = GetTypeGuard::s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
    }
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"GoToQuestMessage");
        return &s_name;
    }
    virtual void Read(Messages::DataStream *ar);
    static Messages::Message *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    typedef struct GetType GetTypeGuard;
    ECBase::ECString text; // +0x04
    bool flag;
};
} // namespace GUI
