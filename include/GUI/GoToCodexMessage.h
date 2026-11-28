#pragma once
#include "Messages/Message.h"
#include "VC8StringOperations.h"
#include "ECBase/ECString.h"
namespace GUI
{
// vftable 0x00B02078: slot 5 Read 0x006092D0, slot 6 GetName 0x006092F0.
class GoToCodexMessage : public Messages::Message
{
  public:
    GoToCodexMessage();
    GoToCodexMessage(const GoToCodexMessage &other);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual ~GoToCodexMessage()
    {
    }
    virtual void Read(void *ar);
    virtual void *GetName();
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
    ECBase::ECString text; // +4: DragonAgeGUISystem::HandleMessage_GoToCodexMessage passes it
                           // to GUIJournal::GoToCodex (0x0060694A), an ECString setter
};
} // namespace GUI
