#include "GUI/DragonAgeGUISystem.h"
#include <windows.h>
#include "SetFullScreenGUIMessage.h"  // verified class header (tools/adopt.py)

namespace Messages {
bool Send(void* param_1, void* param_2);
}

namespace GUI {
class GUIJournal {
public:
    void GoToCodex(void* codex);
};

}

// FUNCTION: 0x00606910
bool GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage(const ::GUI::GoToCodexMessage& message_)
{
    void* message = (void*)&message_;
    GUIJournal* journal = (GUIJournal*)Scene(9);
    if (journal != 0) {
        journal->GoToCodex((char*)message + 4);
    }
    struct JournalName {
        int storage[7];
        __forceinline JournalName() { ((ECBase::ECString*)storage)->ECBase::ECString::ECString(L"Journal"); }
        __forceinline ~JournalName() { ((ECBase::ECString*)storage)->ECBase::ECString::~ECString(); }
        __forceinline ECBase::ECString& value() { return *(ECBase::ECString*)storage; }
    } name;
    {
        Messages::Send(&SetFullScreenGUIMessage(name.value()), this);
    }
    return true;
}







