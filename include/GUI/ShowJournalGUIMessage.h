#pragma once
#include "Messages/Message.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }

namespace GUI
{
class ShowJournalGUIMessage : public Messages::Message
{
  public:
    ShowJournalGUIMessage()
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
        return new GUI::ShowJournalGUIMessage(*this);
    }
    virtual void InitType()
    {
        if ((GetType::s_guard & 1) == 0)
        {
            GetType::s_guard = GetType::s_guard | 1;
            Messages::ClassInfoLink link(&s_classInfo, &Messages::Message::s_classInfo);
        }
    }
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"ShowJournalGUIMessage");
        return &s_name;
    }
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
} // namespace GUI
