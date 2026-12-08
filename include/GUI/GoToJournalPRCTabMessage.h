#pragma once
#include "Messages/Message.h"
#include "VC8StringOperations.h"
#include "ECBase/ECString.h"
namespace Messages { struct ClassInfo; }
namespace GUI
{
class GoToJournalPRCTabMessage : public Messages::Message
{
  public:
    GoToJournalPRCTabMessage();
    GoToJournalPRCTabMessage(const GoToJournalPRCTabMessage &);
    virtual ECBase::ECString *GetName();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    ECBase::ECString name; // +4: HandleMessage_GoToJournalPRCTabMessage passes it
                           // to GUIJournal::GoToJournalPRCTab, an ECString setter
    static Messages::Message *Create();
    DAO_DECLARE_CLASS_INFO_FORCED(Messages::Message::StaticClassInfo())
};
} // namespace GUI
