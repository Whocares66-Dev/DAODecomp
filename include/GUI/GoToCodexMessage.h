#pragma once
#include "Messages/Message.h"
#include "VC8StringOperations.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
// vftable 0x00B02078: slot 5 Read 0x006092D0, slot 6 GetName 0x006092F0.
class GoToCodexMessage : public Messages::Message
{
  public:
    GoToCodexMessage();
    GoToCodexMessage(const GoToCodexMessage &other);
    virtual Messages::ClassInfo *GetType() const
    {
        return StaticClassInfo();
    }
    virtual Messages::Message *Clone()
    {
        return new GoToCodexMessage(*this);
    }
    virtual void InitType()
    {
        StaticClassInfo();
    }
    virtual void Read(Messages::DataStream *ar);
    virtual ECBase::ECString *GetName()
    {
        static ECBase::ECString s_name(L"GoToCodexMessage");
        return &s_name;
    }
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
    ECBase::ECString text; // +4: DragonAgeGUISystem::HandleMessage_GoToCodexMessage passes it
                           // to GUIJournal::GoToCodex (0x0060694A), an ECString setter
};
} // namespace GUI
