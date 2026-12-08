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
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new GUI::ShowJournalGUIMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"ShowJournalGUIMessage");
        return &s_name;
    }
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
} // namespace GUI
